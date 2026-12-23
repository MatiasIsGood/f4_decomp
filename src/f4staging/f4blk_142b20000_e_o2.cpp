// src/f4staging/f4blk_142b20000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x142b2e040
namespace f4m_142b2e040 {
extern "C" {
    extern uint32_t DAT_142f82184;
    extern uint32_t DAT_14388c9d8;
    extern uint64_t DAT_14388ca58;
    extern uint64_t DAT_14388ca60;
    extern uint64_t DAT_14388ca68;
    extern uint64_t DAT_14388ca70;
}

extern "C" void FUN_142b2e040()
{
    DAT_14388c9d8 = DAT_142f82184;
    DAT_14388ca58 = 0;
    DAT_14388ca60 = 0;
    DAT_14388ca68 = 0;
    DAT_14388ca70 = 0;
}
}   // namespace f4m_142b2e040

// @f4 0x142b2e070
namespace f4m_142b2e070 {
extern "C" {
    extern uint32_t DAT_142f819fc;
    extern uint32_t DAT_14388c858;
    extern uint64_t DAT_14388c8d8;
    extern uint64_t DAT_14388c8e0;
    extern uint64_t DAT_14388c8e8;
    extern uint64_t DAT_14388c8f0;
}

extern "C" void FUN_142b2e070()
{
    DAT_14388c858 = DAT_142f819fc;
    DAT_14388c8d8 = 0;
    DAT_14388c8e0 = 0;
    DAT_14388c8e8 = 0;
    DAT_14388c8f0 = 0;
}
}   // namespace f4m_142b2e070

// @f4 0x142b2e0a0
namespace f4m_142b2e0a0 {
extern const uint32_t DAT_142f80a34;
extern uint32_t DAT_143890818;
extern char DAT_143890858[0x60];

void FUN_142b2e0a0()
{
    DAT_143890818 = DAT_142f80a34;
    memset(DAT_143890858, 0, 0x60);
}
}   // namespace f4m_142b2e0a0

// @f4 0x142b2e0c0
namespace f4m_142b2e0c0 {
extern const uint32_t DAT_142f80f08;
extern uint32_t DAT_143890b18;
extern char DAT_143890b58[0x60];

void FUN_142b2e0c0()
{
    DAT_143890b18 = DAT_142f80f08;
    memset(DAT_143890b58, 0, 0x60);
}
}   // namespace f4m_142b2e0c0

// @f4 0x142b2e0e0
namespace f4m_142b2e0e0 {
extern int DAT_142f812c8;
extern int DAT_143890bd8;
extern void* DAT_143890c38;
extern void* DAT_143890c40;
extern void* DAT_143890c48;
extern void* DAT_143890c50;
extern void* DAT_143890c58;
extern void* DAT_143890c60;
extern void* DAT_143890c68;
extern void* DAT_143890c70;

int FUN_142b2e0e0()
{
    DAT_143890bd8 = DAT_142f812c8;
    DAT_143890c38 = 0;
    DAT_143890c40 = 0;
    DAT_143890c48 = 0;
    DAT_143890c50 = 0;
    DAT_143890c58 = 0;
    DAT_143890c60 = 0;
    DAT_143890c68 = 0;
    DAT_143890c70 = 0;
    return 0;
}
}   // namespace f4m_142b2e0e0

// @f4 0x142b2e130
namespace f4m_142b2e130 {
// Globals this routine touches, each bound to its original address.  src: reasoned name (the mirrored counter and the
// cleared cache slots are the only state this reset writes).
extern uint32_t DAT_142f80a3c;  // live value copied into the mirror
extern uint32_t DAT_143890998;  // mirrored copy of the live value
extern uint64_t DAT_1438909f8;  // cache slots cleared below
extern uint64_t DAT_143890a00;
extern uint64_t DAT_143890a08;
extern uint64_t DAT_143890a10;
extern uint64_t DAT_143890a18;
extern uint64_t DAT_143890a20;
extern uint64_t DAT_143890a28;
extern uint64_t DAT_143890a30;

// Copy the live counter into its mirror and clear the cached slots.  src: reasoned name (state reset)
void FUN_142b2e130(void)
{
    DAT_143890998 = DAT_142f80a3c;
    DAT_1438909f8 = 0;
    DAT_143890a00 = 0;
    DAT_143890a08 = 0;
    DAT_143890a10 = 0;
    DAT_143890a18 = 0;
    DAT_143890a20 = 0;
    DAT_143890a28 = 0;
    DAT_143890a30 = 0;
}
}   // namespace f4m_142b2e130

// @f4 0x142b2e180
namespace f4m_142b2e180 {
extern int DAT_142f80a3c;
extern int DAT_143890a58;
extern void* DAT_143890ab8;
extern void* DAT_143890ac0;
extern void* DAT_143890ac8;
extern void* DAT_143890ad0;
extern void* DAT_143890ad8;
extern void* DAT_143890ae0;
extern void* DAT_143890ae8;
extern void* DAT_143890af0;

int FUN_142b2e180()
{
    DAT_143890a58 = DAT_142f80a3c;
    DAT_143890ab8 = 0;
    DAT_143890ac0 = 0;
    DAT_143890ac8 = 0;
    DAT_143890ad0 = 0;
    DAT_143890ad8 = 0;
    DAT_143890ae0 = 0;
    DAT_143890ae8 = 0;
    DAT_143890af0 = 0;
    return 0;
}
}   // namespace f4m_142b2e180

// @f4 0x142b2e1d0
namespace f4m_142b2e1d0 {
extern const uint32_t DAT_142f80a34;
extern uint32_t DAT_1438908d8;
extern char DAT_143890918[0x60];

void FUN_142b2e1d0()
{
    DAT_1438908d8 = DAT_142f80a34;
    memset(DAT_143890918, 0, 0x60);
}
}   // namespace f4m_142b2e1d0

// @f4 0x142b2e1f0
namespace f4m_142b2e1f0 {
extern const uint32_t DAT_142f8a55c;
extern uint32_t DAT_14388df98;
extern char DAT_14388dfd8[0x60];

void FUN_142b2e1f0()
{
    DAT_14388df98 = DAT_142f8a55c;
    memset(DAT_14388dfd8, 0, 0x60);
}
}   // namespace f4m_142b2e1f0

// @f4 0x142b2e210
namespace f4m_142b2e210 {
extern const uint32_t DAT_142f748b8;
extern uint32_t DAT_143889f18;
extern char DAT_143889f58[0x60];

void FUN_142b2e210()
{
    DAT_143889f18 = DAT_142f748b8;
    memset(DAT_143889f58, 0, 0x60);
}
}   // namespace f4m_142b2e210

// @f4 0x142b2e230
namespace f4m_142b2e230 {
extern const uint32_t DAT_142f751d4;
extern uint32_t DAT_14388a218;
extern char DAT_14388a258[0x60];

void FUN_142b2e230()
{
    DAT_14388a218 = DAT_142f751d4;
    memset(DAT_14388a258, 0, 0x60);
}
}   // namespace f4m_142b2e230

// @f4 0x142b2e250
namespace f4m_142b2e250 {
extern int DAT_142f751dc;
extern int DAT_14388a2d8;
extern void* DAT_14388a338;
extern void* DAT_14388a340;
extern void* DAT_14388a348;
extern void* DAT_14388a350;
extern void* DAT_14388a358;
extern void* DAT_14388a360;
extern void* DAT_14388a368;
extern void* DAT_14388a370;

int FUN_142b2e250()
{
    DAT_14388a2d8 = DAT_142f751dc;
    DAT_14388a338 = 0;
    DAT_14388a340 = 0;
    DAT_14388a348 = 0;
    DAT_14388a350 = 0;
    DAT_14388a358 = 0;
    DAT_14388a360 = 0;
    DAT_14388a368 = 0;
    DAT_14388a370 = 0;
    return 0;
}
}   // namespace f4m_142b2e250

// @f4 0x142b2e2a0
namespace f4m_142b2e2a0 {
extern int DAT_142f748bc;
extern int DAT_14388a098;
extern void* DAT_14388a0f8;
extern void* DAT_14388a100;
extern void* DAT_14388a108;
extern void* DAT_14388a110;
extern void* DAT_14388a118;
extern void* DAT_14388a120;
extern void* DAT_14388a128;
extern void* DAT_14388a130;

int FUN_142b2e2a0()
{
    DAT_14388a098 = DAT_142f748bc;
    DAT_14388a0f8 = 0;
    DAT_14388a100 = 0;
    DAT_14388a108 = 0;
    DAT_14388a110 = 0;
    DAT_14388a118 = 0;
    DAT_14388a120 = 0;
    DAT_14388a128 = 0;
    DAT_14388a130 = 0;
    return 0;
}
}   // namespace f4m_142b2e2a0

// @f4 0x142b2e2f0
namespace f4m_142b2e2f0 {
extern int DAT_142f748bc;
extern int DAT_14388a158;
extern void* DAT_14388a1b8;
extern void* DAT_14388a1c0;
extern void* DAT_14388a1c8;
extern void* DAT_14388a1d0;
extern void* DAT_14388a1d8;
extern void* DAT_14388a1e0;
extern void* DAT_14388a1e8;
extern void* DAT_14388a1f0;

int FUN_142b2e2f0()
{
    DAT_14388a158 = DAT_142f748bc;
    DAT_14388a1b8 = 0;
    DAT_14388a1c0 = 0;
    DAT_14388a1c8 = 0;
    DAT_14388a1d0 = 0;
    DAT_14388a1d8 = 0;
    DAT_14388a1e0 = 0;
    DAT_14388a1e8 = 0;
    DAT_14388a1f0 = 0;
    return 0;
}
}   // namespace f4m_142b2e2f0

// @f4 0x142b2e340
namespace f4m_142b2e340 {
extern const uint32_t DAT_142f748b8;
extern uint32_t DAT_143889fd8;
extern char DAT_14388a018[0x60];

void FUN_142b2e340()
{
    DAT_143889fd8 = DAT_142f748b8;
    memset(DAT_14388a018, 0, 0x60);
}
}   // namespace f4m_142b2e340

// @f4 0x142b2e360
namespace f4m_142b2e360 {
extern int DAT_142f7687c;
extern int DAT_14388a698;
extern void* DAT_14388a6f8;
extern void* DAT_14388a700;
extern void* DAT_14388a708;
extern void* DAT_14388a710;
extern void* DAT_14388a718;
extern void* DAT_14388a720;
extern void* DAT_14388a728;
extern void* DAT_14388a730;

int FUN_142b2e360()
{
    DAT_14388a698 = DAT_142f7687c;
    DAT_14388a6f8 = 0;
    DAT_14388a700 = 0;
    DAT_14388a708 = 0;
    DAT_14388a710 = 0;
    DAT_14388a718 = 0;
    DAT_14388a720 = 0;
    DAT_14388a728 = 0;
    DAT_14388a730 = 0;
    return 0;
}
}   // namespace f4m_142b2e360

// @f4 0x142b2e3b0
namespace f4m_142b2e3b0 {
extern int DAT_142f76b48;
extern int DAT_14388a818;
extern void* DAT_14388a878;
extern void* DAT_14388a880;
extern void* DAT_14388a888;
extern void* DAT_14388a890;
extern void* DAT_14388a898;
extern void* DAT_14388a8a0;
extern void* DAT_14388a8a8;
extern void* DAT_14388a8b0;

int FUN_142b2e3b0()
{
    DAT_14388a818 = DAT_142f76b48;
    DAT_14388a878 = 0;
    DAT_14388a880 = 0;
    DAT_14388a888 = 0;
    DAT_14388a890 = 0;
    DAT_14388a898 = 0;
    DAT_14388a8a0 = 0;
    DAT_14388a8a8 = 0;
    DAT_14388a8b0 = 0;
    return 0;
}
}   // namespace f4m_142b2e3b0

// @f4 0x142b2e400
namespace f4m_142b2e400 {
extern const uint32_t DAT_142f7687c;
extern uint32_t DAT_14388a758;
extern void* DAT_14388a7b8[8];

// src: reasoned name from the DXBC descriptor and the eight adjacent slots it initializes.
void InitializeD3DShaderDescriptorSlots()
{
    DAT_14388a758 = DAT_142f7687c;
    for (unsigned int slot = 0; slot < 8; ++slot) {
        DAT_14388a7b8[slot] = nullptr;
    }
}
}   // namespace f4m_142b2e400

// @f4 0x142b2e450
namespace f4m_142b2e450 {
extern "C" {
    extern uint32_t DAT_142f770b4;
    extern uint32_t DAT_14388a8d8;
    extern uint64_t DAT_14388a958;
    extern uint64_t DAT_14388a960;
    extern uint64_t DAT_14388a968;
    extern uint64_t DAT_14388a970;
}

extern "C" void FUN_142b2e450()
{
    DAT_14388a8d8 = DAT_142f770b4;
    DAT_14388a958 = 0;
    DAT_14388a960 = 0;
    DAT_14388a968 = 0;
    DAT_14388a970 = 0;
}
}   // namespace f4m_142b2e450

// @f4 0x142b2e480
namespace f4m_142b2e480 {
extern "C" {
    extern uint32_t DAT_142f77dec;
    extern uint32_t DAT_14388aa58;
    extern uint64_t DAT_14388aad8;
    extern uint64_t DAT_14388aae0;
    extern uint64_t DAT_14388aae8;
    extern uint64_t DAT_14388aaf0;
}

extern "C" void FUN_142b2e480()
{
    DAT_14388aa58 = DAT_142f77dec;
    DAT_14388aad8 = 0;
    DAT_14388aae0 = 0;
    DAT_14388aae8 = 0;
    DAT_14388aaf0 = 0;
}
}   // namespace f4m_142b2e480

// @f4 0x142b2e4b0
namespace f4m_142b2e4b0 {
extern "C" {
    extern uint32_t DAT_142f770b4;
    extern uint32_t DAT_14388a998;
    extern uint64_t DAT_14388aa18;
    extern uint64_t DAT_14388aa20;
    extern uint64_t DAT_14388aa28;
    extern uint64_t DAT_14388aa30;
}

extern "C" void FUN_142b2e4b0()
{
    DAT_14388a998 = DAT_142f770b4;
    DAT_14388aa18 = 0;
    DAT_14388aa20 = 0;
    DAT_14388aa28 = 0;
    DAT_14388aa30 = 0;
}
}   // namespace f4m_142b2e4b0

// @f4 0x142b2e4e0
namespace f4m_142b2e4e0 {
extern uint32_t DAT_142f8b26c;
extern uint32_t DAT_14388e1d8;
extern uint64_t DAT_14388e238;
extern uint64_t DAT_14388e240;
extern uint64_t DAT_14388e248;
extern uint64_t DAT_14388e250;
extern uint64_t DAT_14388e258;
extern uint64_t DAT_14388e260;
extern uint64_t DAT_14388e268;
extern uint64_t DAT_14388e270;

void FUN_142b2e4e0()
{
    DAT_14388e1d8 = DAT_142f8b26c;
    DAT_14388e238 = 0;
    DAT_14388e240 = 0;
    DAT_14388e248 = 0;
    DAT_14388e250 = 0;
    DAT_14388e258 = 0;
    DAT_14388e260 = 0;
    DAT_14388e268 = 0;
    DAT_14388e270 = 0;
}
}   // namespace f4m_142b2e4e0

// @f4 0x142b2e530
namespace f4m_142b2e530 {
extern int DAT_142f8c0dc;
extern int DAT_14388e358;
extern void* DAT_14388e3b8;
extern void* DAT_14388e3c0;
extern void* DAT_14388e3c8;
extern void* DAT_14388e3d0;
extern void* DAT_14388e3d8;
extern void* DAT_14388e3e0;
extern void* DAT_14388e3e8;
extern void* DAT_14388e3f0;

int FUN_142b2e530()
{
    DAT_14388e358 = DAT_142f8c0dc;
    DAT_14388e3b8 = 0;
    DAT_14388e3c0 = 0;
    DAT_14388e3c8 = 0;
    DAT_14388e3d0 = 0;
    DAT_14388e3d8 = 0;
    DAT_14388e3e0 = 0;
    DAT_14388e3e8 = 0;
    DAT_14388e3f0 = 0;
    return 0;
}
}   // namespace f4m_142b2e530

// @f4 0x142b2e580
namespace f4m_142b2e580 {
extern int DAT_142f8b26c;
extern int DAT_14388e298;
extern void* DAT_14388e2f8;
extern void* DAT_14388e300;
extern void* DAT_14388e308;
extern void* DAT_14388e310;
extern void* DAT_14388e318;
extern void* DAT_14388e320;
extern void* DAT_14388e328;
extern void* DAT_14388e330;

int FUN_142b2e580()
{
    DAT_14388e298 = DAT_142f8b26c;
    DAT_14388e2f8 = 0;
    DAT_14388e300 = 0;
    DAT_14388e308 = 0;
    DAT_14388e310 = 0;
    DAT_14388e318 = 0;
    DAT_14388e320 = 0;
    DAT_14388e328 = 0;
    DAT_14388e330 = 0;
    return 0;
}
}   // namespace f4m_142b2e580

// @f4 0x142b2e5d0
namespace f4m_142b2e5d0 {
extern "C" {
    extern uint32_t DAT_142f8b264;
    extern uint32_t DAT_14388e058;
    extern uint64_t DAT_14388e0d8;
    extern uint64_t DAT_14388e0e0;
    extern uint64_t DAT_14388e0e8;
    extern uint64_t DAT_14388e0f0;
}

extern "C" void FUN_142b2e5d0()
{
    DAT_14388e058 = DAT_142f8b264;
    DAT_14388e0d8 = 0;
    DAT_14388e0e0 = 0;
    DAT_14388e0e8 = 0;
    DAT_14388e0f0 = 0;
}
}   // namespace f4m_142b2e5d0

// @f4 0x142b2e600
namespace f4m_142b2e600 {
extern "C" {
    extern uint32_t DAT_142f8b264;
    extern uint32_t DAT_14388e118;
    extern uint64_t DAT_14388e198;
    extern uint64_t DAT_14388e1a0;
    extern uint64_t DAT_14388e1a8;
    extern uint64_t DAT_14388e1b0;
}

extern "C" void FUN_142b2e600()
{
    DAT_14388e118 = DAT_142f8b264;
    DAT_14388e198 = 0;
    DAT_14388e1a0 = 0;
    DAT_14388e1a8 = 0;
    DAT_14388e1b0 = 0;
}
}   // namespace f4m_142b2e600

// @f4 0x142b2e630
namespace f4m_142b2e630 {
extern int DAT_142f75848;
extern int DAT_14388a398;
extern void* DAT_14388a3f8;
extern void* DAT_14388a400;
extern void* DAT_14388a408;
extern void* DAT_14388a410;
extern void* DAT_14388a418;
extern void* DAT_14388a420;
extern void* DAT_14388a428;
extern void* DAT_14388a430;

int FUN_142b2e630()
{
    DAT_14388a398 = DAT_142f75848;
    DAT_14388a3f8 = 0;
    DAT_14388a400 = 0;
    DAT_14388a408 = 0;
    DAT_14388a410 = 0;
    DAT_14388a418 = 0;
    DAT_14388a420 = 0;
    DAT_14388a428 = 0;
    DAT_14388a430 = 0;
    return 0;
}
}   // namespace f4m_142b2e630

// @f4 0x142b2e680
namespace f4m_142b2e680 {
extern int DAT_142f761dc;
extern int DAT_14388a518;
extern void* DAT_14388a578;
extern void* DAT_14388a580;
extern void* DAT_14388a588;
extern void* DAT_14388a590;
extern void* DAT_14388a598;
extern void* DAT_14388a5a0;
extern void* DAT_14388a5a8;
extern void* DAT_14388a5b0;

int FUN_142b2e680()
{
    DAT_14388a518 = DAT_142f761dc;
    DAT_14388a578 = 0;
    DAT_14388a580 = 0;
    DAT_14388a588 = 0;
    DAT_14388a590 = 0;
    DAT_14388a598 = 0;
    DAT_14388a5a0 = 0;
    DAT_14388a5a8 = 0;
    DAT_14388a5b0 = 0;
    return 0;
}
}   // namespace f4m_142b2e680

// @f4 0x142b2e6d0
namespace f4m_142b2e6d0 {
extern "C" {
    extern uint32_t DAT_142f76874;
    extern uint32_t DAT_14388a5d8;
    extern uint64_t DAT_14388a658;
    extern uint64_t DAT_14388a660;
    extern uint64_t DAT_14388a668;
    extern uint64_t DAT_14388a670;
}

extern "C" void FUN_142b2e6d0()
{
    DAT_14388a5d8 = DAT_142f76874;
    DAT_14388a658 = 0;
    DAT_14388a660 = 0;
    DAT_14388a668 = 0;
    DAT_14388a670 = 0;
}
}   // namespace f4m_142b2e6d0

// @f4 0x142b2e700
namespace f4m_142b2e700 {
extern "C" {
    extern uint32_t DAT_142f761d4;
    extern uint32_t DAT_14388a458;
    extern uint64_t DAT_14388a4d8;
    extern uint64_t DAT_14388a4e0;
    extern uint64_t DAT_14388a4e8;
    extern uint64_t DAT_14388a4f0;
}

extern "C" void FUN_142b2e700()
{
    DAT_14388a458 = DAT_142f761d4;
    DAT_14388a4d8 = 0;
    DAT_14388a4e0 = 0;
    DAT_14388a4e8 = 0;
    DAT_14388a4f0 = 0;
}
}   // namespace f4m_142b2e700

// @f4 0x142b2e730
namespace f4m_142b2e730 {
extern const uint32_t DAT_142f748b8;
extern uint32_t DAT_14388fa98;
extern char DAT_14388fad8[0x60];

void FUN_142b2e730()
{
    DAT_14388fa98 = DAT_142f748b8;
    memset(DAT_14388fad8, 0, 0x60);
}
}   // namespace f4m_142b2e730

// @f4 0x142b2e750
namespace f4m_142b2e750 {
extern const uint32_t DAT_142f751d4;
extern uint32_t DAT_14388fd98;
extern char DAT_14388fdd8[0x60];

void FUN_142b2e750()
{
    DAT_14388fd98 = DAT_142f751d4;
    memset(DAT_14388fdd8, 0, 0x60);
}
}   // namespace f4m_142b2e750

// @f4 0x142b2e770
namespace f4m_142b2e770 {
extern int DAT_142f751dc;
extern int DAT_14388fe58;
extern void* DAT_14388feb8;
extern void* DAT_14388fec0;
extern void* DAT_14388fec8;
extern void* DAT_14388fed0;
extern void* DAT_14388fed8;
extern void* DAT_14388fee0;
extern void* DAT_14388fee8;
extern void* DAT_14388fef0;

int FUN_142b2e770()
{
    DAT_14388fe58 = DAT_142f751dc;
    DAT_14388feb8 = 0;
    DAT_14388fec0 = 0;
    DAT_14388fec8 = 0;
    DAT_14388fed0 = 0;
    DAT_14388fed8 = 0;
    DAT_14388fee0 = 0;
    DAT_14388fee8 = 0;
    DAT_14388fef0 = 0;
    return 0;
}
}   // namespace f4m_142b2e770

// @f4 0x142b2e7c0
namespace f4m_142b2e7c0 {
extern int DAT_142f748bc;
extern int DAT_14388fc18;
extern void* DAT_14388fc78;
extern void* DAT_14388fc80;
extern void* DAT_14388fc88;
extern void* DAT_14388fc90;
extern void* DAT_14388fc98;
extern void* DAT_14388fca0;
extern void* DAT_14388fca8;
extern void* DAT_14388fcb0;

int FUN_142b2e7c0()
{
    DAT_14388fc18 = DAT_142f748bc;
    DAT_14388fc78 = 0;
    DAT_14388fc80 = 0;
    DAT_14388fc88 = 0;
    DAT_14388fc90 = 0;
    DAT_14388fc98 = 0;
    DAT_14388fca0 = 0;
    DAT_14388fca8 = 0;
    DAT_14388fcb0 = 0;
    return 0;
}
}   // namespace f4m_142b2e7c0

// @f4 0x142b2e810
namespace f4m_142b2e810 {
extern int DAT_142f748bc;
extern int DAT_14388fcd8;
extern void* DAT_14388fd38;
extern void* DAT_14388fd40;
extern void* DAT_14388fd48;
extern void* DAT_14388fd50;
extern void* DAT_14388fd58;
extern void* DAT_14388fd60;
extern void* DAT_14388fd68;
extern void* DAT_14388fd70;

int FUN_142b2e810()
{
    DAT_14388fcd8 = DAT_142f748bc;
    DAT_14388fd38 = 0;
    DAT_14388fd40 = 0;
    DAT_14388fd48 = 0;
    DAT_14388fd50 = 0;
    DAT_14388fd58 = 0;
    DAT_14388fd60 = 0;
    DAT_14388fd68 = 0;
    DAT_14388fd70 = 0;
    return 0;
}
}   // namespace f4m_142b2e810

// @f4 0x142b2e860
namespace f4m_142b2e860 {
extern const uint32_t DAT_142f748b8;
extern uint32_t DAT_14388fb58;
extern char DAT_14388fb98[0x60];

void FUN_142b2e860()
{
    DAT_14388fb58 = DAT_142f748b8;
    memset(DAT_14388fb98, 0, 0x60);
}
}   // namespace f4m_142b2e860

// @f4 0x142b2e880
namespace f4m_142b2e880 {
extern const uint32_t DAT_142f880ac;
extern uint32_t DAT_14388db18;
extern char DAT_14388db58[0x60];

void FUN_142b2e880()
{
    DAT_14388db18 = DAT_142f880ac;
    memset(DAT_14388db58, 0, 0x60);
}
}   // namespace f4m_142b2e880

// @f4 0x142b2e8a0
namespace f4m_142b2e8a0 {
extern const uint32_t DAT_142f4ec04;
extern uint32_t DAT_143889318;
extern char DAT_143889358[0x60];

void FUN_142b2e8a0()
{
    DAT_143889318 = DAT_142f4ec04;
    memset(DAT_143889358, 0, 0x60);
}
}   // namespace f4m_142b2e8a0

// @f4 0x142b2e8c0
namespace f4m_142b2e8c0 {
extern const uint32_t DAT_142f542d8;
extern uint32_t DAT_143889618;
extern char DAT_143889658[0x60];

void FUN_142b2e8c0()
{
    DAT_143889618 = DAT_142f542d8;
    memset(DAT_143889658, 0, 0x60);
}
}   // namespace f4m_142b2e8c0

// @f4 0x142b2e8e0
namespace f4m_142b2e8e0 {
extern const uint32_t DAT_142f57278;
extern uint32_t DAT_1438896d8;
extern void* DAT_143889738[8];

void FUN_142b2e8e0()
{
    DAT_1438896d8 = DAT_142f57278;
    memset(DAT_143889738, 0, sizeof(DAT_143889738));
}
}   // namespace f4m_142b2e8e0

// @f4 0x142b2e930
namespace f4m_142b2e930 {
extern int DAT_142f50c28;
extern int DAT_143889498;
extern void* DAT_1438894f8;
extern void* DAT_143889500;
extern void* DAT_143889508;
extern void* DAT_143889510;
extern void* DAT_143889518;
extern void* DAT_143889520;
extern void* DAT_143889528;
extern void* DAT_143889530;

int FUN_142b2e930()
{
    DAT_143889498 = DAT_142f50c28;
    DAT_1438894f8 = 0;
    DAT_143889500 = 0;
    DAT_143889508 = 0;
    DAT_143889510 = 0;
    DAT_143889518 = 0;
    DAT_143889520 = 0;
    DAT_143889528 = 0;
    DAT_143889530 = 0;
    return 0;
}
}   // namespace f4m_142b2e930

// @f4 0x142b2e980
namespace f4m_142b2e980 {
extern const uint32_t DAT_142f50c28;
extern uint32_t DAT_143889558;
extern void* DAT_1438895b8;
extern void* DAT_1438895c0;
extern void* DAT_1438895c8;
extern void* DAT_1438895d0;
extern void* DAT_1438895d8;
extern void* DAT_1438895e0;
extern void* DAT_1438895e8;
extern void* DAT_1438895f0;

void FUN_142b2e980()
{
    DAT_143889558 = DAT_142f50c28;
    DAT_1438895b8 = 0;
    DAT_1438895c0 = 0;
    DAT_1438895c8 = 0;
    DAT_1438895d0 = 0;
    DAT_1438895d8 = 0;
    DAT_1438895e0 = 0;
    DAT_1438895e8 = 0;
    DAT_1438895f0 = 0;
}
}   // namespace f4m_142b2e980

// @f4 0x142b2e9d0
namespace f4m_142b2e9d0 {
extern const uint32_t DAT_142f4ec04;
extern uint32_t DAT_1438893d8;
extern char DAT_143889418[0x60];

void FUN_142b2e9d0()
{
    DAT_1438893d8 = DAT_142f4ec04;
    memset(DAT_143889418, 0, 0x60);
}
}   // namespace f4m_142b2e9d0

// @f4 0x142b2e9f0
namespace f4m_142b2e9f0 {
extern int DAT_142f65cbc;
extern int DAT_143889a98;
extern void* DAT_143889af8;
extern void* DAT_143889b00;
extern void* DAT_143889b08;
extern void* DAT_143889b10;
extern void* DAT_143889b18;
extern void* DAT_143889b20;
extern void* DAT_143889b28;
extern void* DAT_143889b30;

int FUN_142b2e9f0()
{
    DAT_143889a98 = DAT_142f65cbc;
    DAT_143889af8 = 0;
    DAT_143889b00 = 0;
    DAT_143889b08 = 0;
    DAT_143889b10 = 0;
    DAT_143889b18 = 0;
    DAT_143889b20 = 0;
    DAT_143889b28 = 0;
    DAT_143889b30 = 0;
    return 0;
}
}   // namespace f4m_142b2e9f0

// @f4 0x142b2ea40
namespace f4m_142b2ea40 {
extern int DAT_142f694ac;
extern int DAT_143889c18;
extern void* DAT_143889c78;
extern void* DAT_143889c80;
extern void* DAT_143889c88;
extern void* DAT_143889c90;
extern void* DAT_143889c98;
extern void* DAT_143889ca0;
extern void* DAT_143889ca8;
extern void* DAT_143889cb0;

int FUN_142b2ea40()
{
    DAT_143889c18 = DAT_142f694ac;
    DAT_143889c78 = 0;
    DAT_143889c80 = 0;
    DAT_143889c88 = 0;
    DAT_143889c90 = 0;
    DAT_143889c98 = 0;
    DAT_143889ca0 = 0;
    DAT_143889ca8 = 0;
    DAT_143889cb0 = 0;
    return 0;
}
}   // namespace f4m_142b2ea40

// @f4 0x142b2ea90
namespace f4m_142b2ea90 {
extern int DAT_142f65cbc;
extern int DAT_143889b58;
extern void* DAT_143889bb8;
extern void* DAT_143889bc0;
extern void* DAT_143889bc8;
extern void* DAT_143889bd0;
extern void* DAT_143889bd8;
extern void* DAT_143889be0;
extern void* DAT_143889be8;
extern void* DAT_143889bf0;

int FUN_142b2ea90()
{
    DAT_143889b58 = DAT_142f65cbc;
    DAT_143889bb8 = 0;
    DAT_143889bc0 = 0;
    DAT_143889bc8 = 0;
    DAT_143889bd0 = 0;
    DAT_143889bd8 = 0;
    DAT_143889be0 = 0;
    DAT_143889be8 = 0;
    DAT_143889bf0 = 0;
    return 0;
}
}   // namespace f4m_142b2ea90

// @f4 0x142b2eae0
namespace f4m_142b2eae0 {
extern "C" {
    extern uint32_t DAT_142f6e4b8;
    extern uint32_t DAT_143889cd8;
    extern uint64_t DAT_143889d58;
    extern uint64_t DAT_143889d60;
    extern uint64_t DAT_143889d68;
    extern uint64_t DAT_143889d70;
}

extern "C" void FUN_142b2eae0()
{
    DAT_143889cd8 = DAT_142f6e4b8;
    DAT_143889d58 = 0;
    DAT_143889d60 = 0;
    DAT_143889d68 = 0;
    DAT_143889d70 = 0;
}
}   // namespace f4m_142b2eae0

// @f4 0x142b2eb10
namespace f4m_142b2eb10 {
extern "C" {
    extern uint32_t DAT_142f70c18;
    extern uint32_t DAT_143889e58;
    extern uint64_t DAT_143889ed8;
    extern uint64_t DAT_143889ee0;
    extern uint64_t DAT_143889ee8;
    extern uint64_t DAT_143889ef0;
}

extern "C" void FUN_142b2eb10()
{
    DAT_143889e58 = DAT_142f70c18;
    DAT_143889ed8 = 0;
    DAT_143889ee0 = 0;
    DAT_143889ee8 = 0;
    DAT_143889ef0 = 0;
}
}   // namespace f4m_142b2eb10

// @f4 0x142b2eb40
namespace f4m_142b2eb40 {
extern "C" {
    extern uint32_t DAT_142f6e4b8;
    extern uint32_t DAT_143889d98;
    extern uint64_t DAT_143889e18;
    extern uint64_t DAT_143889e20;
    extern uint64_t DAT_143889e28;
    extern uint64_t DAT_143889e30;
}

extern "C" void FUN_142b2eb40()
{
    DAT_143889d98 = DAT_142f6e4b8;
    DAT_143889e18 = 0;
    DAT_143889e20 = 0;
    DAT_143889e28 = 0;
    DAT_143889e30 = 0;
}
}   // namespace f4m_142b2eb40

// @f4 0x142b2eb70
namespace f4m_142b2eb70 {
extern int DAT_142f8a0ec;
extern int DAT_14388dd58;
extern void* DAT_14388ddb8;
extern void* DAT_14388ddc0;
extern void* DAT_14388ddc8;
extern void* DAT_14388ddd0;
extern void* DAT_14388ddd8;
extern void* DAT_14388dde0;
extern void* DAT_14388dde8;
extern void* DAT_14388ddf0;

int FUN_142b2eb70()
{
    DAT_14388dd58 = DAT_142f8a0ec;
    DAT_14388ddb8 = 0;
    DAT_14388ddc0 = 0;
    DAT_14388ddc8 = 0;
    DAT_14388ddd0 = 0;
    DAT_14388ddd8 = 0;
    DAT_14388dde0 = 0;
    DAT_14388dde8 = 0;
    DAT_14388ddf0 = 0;
    return 0;
}
}   // namespace f4m_142b2eb70

// @f4 0x142b2ebc0
namespace f4m_142b2ebc0 {
// Shader descriptor setup for VS_D3D1xFL11X_VTexUVCxform. // src: PDB 1.10.155
extern const unsigned DAT_142f8a558;
extern unsigned DAT_14388ded8;
extern unsigned __int64 DAT_14388df38;
extern unsigned __int64 DAT_14388df40;
extern unsigned __int64 DAT_14388df48;
extern unsigned __int64 DAT_14388df50;
extern unsigned __int64 DAT_14388df58;
extern unsigned __int64 DAT_14388df60;
extern unsigned __int64 DAT_14388df68;
extern unsigned __int64 DAT_14388df70;

void FUN_142b2ebc0()
{
    DAT_14388ded8 = DAT_142f8a558;

    DAT_14388df38 = 0;
    DAT_14388df40 = 0;
    DAT_14388df48 = 0;
    DAT_14388df50 = 0;
    DAT_14388df58 = 0;
    DAT_14388df60 = 0;
    DAT_14388df68 = 0;
    DAT_14388df70 = 0;
}
}   // namespace f4m_142b2ebc0

// @f4 0x142b2ec10
namespace f4m_142b2ec10 {
extern int DAT_142f8a0ec;
extern int DAT_14388de18;
extern void* DAT_14388de78;
extern void* DAT_14388de80;
extern void* DAT_14388de88;
extern void* DAT_14388de90;
extern void* DAT_14388de98;
extern void* DAT_14388dea0;
extern void* DAT_14388dea8;
extern void* DAT_14388deb0;

int FUN_142b2ec10()
{
    DAT_14388de18 = DAT_142f8a0ec;
    DAT_14388de78 = 0;
    DAT_14388de80 = 0;
    DAT_14388de88 = 0;
    DAT_14388de90 = 0;
    DAT_14388de98 = 0;
    DAT_14388dea0 = 0;
    DAT_14388dea8 = 0;
    DAT_14388deb0 = 0;
    return 0;
}
}   // namespace f4m_142b2ec10

// @f4 0x142b2ec60
namespace f4m_142b2ec60 {
extern "C" {
    extern uint32_t DAT_142f88bac;
    extern uint32_t DAT_14388dbd8;
    extern uint64_t DAT_14388dc58;
    extern uint64_t DAT_14388dc60;
    extern uint64_t DAT_14388dc68;
    extern uint64_t DAT_14388dc70;
}

extern "C" void FUN_142b2ec60()
{
    DAT_14388dbd8 = DAT_142f88bac;
    DAT_14388dc58 = 0;
    DAT_14388dc60 = 0;
    DAT_14388dc68 = 0;
    DAT_14388dc70 = 0;
}
}   // namespace f4m_142b2ec60

// @f4 0x142b2ec90
namespace f4m_142b2ec90 {
extern "C" {
    extern uint32_t DAT_142f88bac;
    extern uint32_t DAT_14388dc98;
    extern uint64_t DAT_14388dd18;
    extern uint64_t DAT_14388dd20;
    extern uint64_t DAT_14388dd28;
    extern uint64_t DAT_14388dd30;
}

extern "C" void FUN_142b2ec90()
{
    DAT_14388dc98 = DAT_142f88bac;
    DAT_14388dd18 = 0;
    DAT_14388dd20 = 0;
    DAT_14388dd28 = 0;
    DAT_14388dd30 = 0;
}
}   // namespace f4m_142b2ec90

// @f4 0x142b2ecc0
namespace f4m_142b2ecc0 {
extern int DAT_142f5ba94;
extern int DAT_143889798;
extern void* DAT_1438897f8;
extern void* DAT_143889800;
extern void* DAT_143889808;
extern void* DAT_143889810;
extern void* DAT_143889818;
extern void* DAT_143889820;
extern void* DAT_143889828;
extern void* DAT_143889830;

int FUN_142b2ecc0()
{
    DAT_143889798 = DAT_142f5ba94;
    DAT_1438897f8 = 0;
    DAT_143889800 = 0;
    DAT_143889808 = 0;
    DAT_143889810 = 0;
    DAT_143889818 = 0;
    DAT_143889820 = 0;
    DAT_143889828 = 0;
    DAT_143889830 = 0;
    return 0;
}
}   // namespace f4m_142b2ecc0

// @f4 0x142b2ed10
namespace f4m_142b2ed10 {
extern int DAT_142f60c6c;
extern int DAT_143889918;
extern void* DAT_143889978;
extern void* DAT_143889980;
extern void* DAT_143889988;
extern void* DAT_143889990;
extern void* DAT_143889998;
extern void* DAT_1438899a0;
extern void* DAT_1438899a8;
extern void* DAT_1438899b0;

int FUN_142b2ed10()
{
    DAT_143889918 = DAT_142f60c6c;
    DAT_143889978 = 0;
    DAT_143889980 = 0;
    DAT_143889988 = 0;
    DAT_143889990 = 0;
    DAT_143889998 = 0;
    DAT_1438899a0 = 0;
    DAT_1438899a8 = 0;
    DAT_1438899b0 = 0;
    return 0;
}
}   // namespace f4m_142b2ed10

// @f4 0x142b2ed60
namespace f4m_142b2ed60 {
extern "C" {
    extern uint32_t DAT_142f62edc;
    extern uint32_t DAT_1438899d8;
    extern uint64_t DAT_143889a58;
    extern uint64_t DAT_143889a60;
    extern uint64_t DAT_143889a68;
    extern uint64_t DAT_143889a70;
}

extern "C" void FUN_142b2ed60()
{
    DAT_1438899d8 = DAT_142f62edc;
    DAT_143889a58 = 0;
    DAT_143889a60 = 0;
    DAT_143889a68 = 0;
    DAT_143889a70 = 0;
}
}   // namespace f4m_142b2ed60

// @f4 0x142b2ed90
namespace f4m_142b2ed90 {
extern "C" {
    extern uint32_t DAT_142f5d64c;
    extern uint32_t DAT_143889858;
    extern uint64_t DAT_1438898d8;
    extern uint64_t DAT_1438898e0;
    extern uint64_t DAT_1438898e8;
    extern uint64_t DAT_1438898f0;
}

extern "C" void FUN_142b2ed90()
{
    DAT_143889858 = DAT_142f5d64c;
    DAT_1438898d8 = 0;
    DAT_1438898e0 = 0;
    DAT_1438898e8 = 0;
    DAT_1438898f0 = 0;
}
}   // namespace f4m_142b2ed90

// @f4 0x142b2edc0
namespace f4m_142b2edc0 {
extern const uint32_t DAT_142f4ec04;
extern uint32_t DAT_14388f618;
extern char DAT_14388f658[0x60];

void FUN_142b2edc0()
{
    DAT_14388f618 = DAT_142f4ec04;
    memset(DAT_14388f658, 0, 0x60);
}
}   // namespace f4m_142b2edc0

// @f4 0x142b2ede0
namespace f4m_142b2ede0 {
extern const uint32_t DAT_142f542d8;
extern uint32_t DAT_14388f918;
extern char DAT_14388f958[0x60];

void FUN_142b2ede0()
{
    DAT_14388f918 = DAT_142f542d8;
    memset(DAT_14388f958, 0, 0x60);
}
}   // namespace f4m_142b2ede0

// @f4 0x142b2ee00
namespace f4m_142b2ee00 {
extern int DAT_142f57278;
extern int DAT_14388f9d8;
extern void* DAT_14388fa38;
extern void* DAT_14388fa40;
extern void* DAT_14388fa48;
extern void* DAT_14388fa50;
extern void* DAT_14388fa58;
extern void* DAT_14388fa60;
extern void* DAT_14388fa68;
extern void* DAT_14388fa70;

int FUN_142b2ee00()
{
    DAT_14388f9d8 = DAT_142f57278;
    DAT_14388fa38 = 0;
    DAT_14388fa40 = 0;
    DAT_14388fa48 = 0;
    DAT_14388fa50 = 0;
    DAT_14388fa58 = 0;
    DAT_14388fa60 = 0;
    DAT_14388fa68 = 0;
    DAT_14388fa70 = 0;
    return 0;
}
}   // namespace f4m_142b2ee00

// @f4 0x142b2ee50
namespace f4m_142b2ee50 {
extern int DAT_142f50c28;
extern int DAT_14388f798;
extern void* DAT_14388f7f8;
extern void* DAT_14388f800;
extern void* DAT_14388f808;
extern void* DAT_14388f810;
extern void* DAT_14388f818;
extern void* DAT_14388f820;
extern void* DAT_14388f828;
extern void* DAT_14388f830;

int FUN_142b2ee50()
{
    DAT_14388f798 = DAT_142f50c28;
    DAT_14388f7f8 = 0;
    DAT_14388f800 = 0;
    DAT_14388f808 = 0;
    DAT_14388f810 = 0;
    DAT_14388f818 = 0;
    DAT_14388f820 = 0;
    DAT_14388f828 = 0;
    DAT_14388f830 = 0;
    return 0;
}
}   // namespace f4m_142b2ee50

// @f4 0x142b2eea0
namespace f4m_142b2eea0 {
// The start-up state reset by this initializer.  src: reasoned name
struct StartupGlobals {
    void* first;    // 0x00
    void* second;   // 0x08
    void* third;    // 0x10
    void* fourth;   // 0x18
    void* fifth;    // 0x20
    void* sixth;    // 0x28
    void* seventh;  // 0x30
    void* eighth;   // 0x38
};

extern int32_t DAT_142f50c28;
extern int32_t DAT_14388f858;
extern StartupGlobals DAT_14388f8b8;

// Copies the default value and clears the stored state.  src: reasoned name
void StartupGlobals_Reset()
{
    DAT_14388f858 = DAT_142f50c28;
    DAT_14388f8b8.first = 0;
    DAT_14388f8b8.second = 0;
    DAT_14388f8b8.third = 0;
    DAT_14388f8b8.fourth = 0;
    DAT_14388f8b8.fifth = 0;
    DAT_14388f8b8.sixth = 0;
    DAT_14388f8b8.seventh = 0;
    DAT_14388f8b8.eighth = 0;
}
}   // namespace f4m_142b2eea0

// @f4 0x142b2eef0
namespace f4m_142b2eef0 {
extern const uint32_t DAT_142f4ec04;
extern uint32_t DAT_14388f6d8;
extern char DAT_14388f718[0x60];

void FUN_142b2eef0()
{
    DAT_14388f6d8 = DAT_142f4ec04;
    memset(DAT_14388f718, 0, 0x60);
}
}   // namespace f4m_142b2eef0

// @f4 0x142b2ef10
namespace f4m_142b2ef10 {
extern int DAT_142f4cdb8;
extern int DAT_14387c4d8;
extern void* DAT_14387c538;
extern void* DAT_14387c540;
extern void* DAT_14387c548;
extern void* DAT_14387c550;
extern void* DAT_14387c558;
extern void* DAT_14387c560;
extern void* DAT_14387c568;
extern void* DAT_14387c570;

int FUN_142b2ef10()
{
    DAT_14387c4d8 = DAT_142f4cdb8;
    DAT_14387c538 = 0;
    DAT_14387c540 = 0;
    DAT_14387c548 = 0;
    DAT_14387c550 = 0;
    DAT_14387c558 = 0;
    DAT_14387c560 = 0;
    DAT_14387c568 = 0;
    DAT_14387c570 = 0;
    return 0;
}
}   // namespace f4m_142b2ef10

// @f4 0x142b2ef60
namespace f4m_142b2ef60 {
extern int DAT_142f41fac;
extern int DAT_14387b2d8;
extern void* DAT_14387b338;
extern void* DAT_14387b340;
extern void* DAT_14387b348;
extern void* DAT_14387b350;
extern void* DAT_14387b358;
extern void* DAT_14387b360;
extern void* DAT_14387b368;
extern void* DAT_14387b370;

int FUN_142b2ef60()
{
    DAT_14387b2d8 = DAT_142f41fac;
    DAT_14387b338 = 0;
    DAT_14387b340 = 0;
    DAT_14387b348 = 0;
    DAT_14387b350 = 0;
    DAT_14387b358 = 0;
    DAT_14387b360 = 0;
    DAT_14387b368 = 0;
    DAT_14387b370 = 0;
    return 0;
}
}   // namespace f4m_142b2ef60

// @f4 0x142b2efb0
namespace f4m_142b2efb0 {
extern int DAT_142f42cc4;
extern int DAT_14387b458;
extern void* DAT_14387b4b8;
extern void* DAT_14387b4c0;
extern void* DAT_14387b4c8;
extern void* DAT_14387b4d0;
extern void* DAT_14387b4d8;
extern void* DAT_14387b4e0;
extern void* DAT_14387b4e8;
extern void* DAT_14387b4f0;

int FUN_142b2efb0()
{
    DAT_14387b458 = DAT_142f42cc4;
    DAT_14387b4b8 = 0;
    DAT_14387b4c0 = 0;
    DAT_14387b4c8 = 0;
    DAT_14387b4d0 = 0;
    DAT_14387b4d8 = 0;
    DAT_14387b4e0 = 0;
    DAT_14387b4e8 = 0;
    DAT_14387b4f0 = 0;
    return 0;
}
}   // namespace f4m_142b2efb0

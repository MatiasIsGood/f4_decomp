// src/f4staging/f4blk_142a50000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a5c010
namespace f4m_142a5c010 {
extern float DAT_14373e384;
extern float DAT_145a05420;
extern float DAT_145a05424;
extern float DAT_145a05428;

void FUN_142a5c010()
{
	DAT_145a05420 = DAT_14373e384;
	DAT_145a05424 = DAT_14373e384;
	DAT_145a05428 = DAT_14373e384;
}
}   // namespace f4m_142a5c010

// @f4 0x142a5c040
namespace f4m_142a5c040 {
extern unsigned char DAT_1438cd038[];
void FUN_142bba7d0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a5c040() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bba7d0);
}
}   // namespace f4m_142a5c040

// @f4 0x142a5c070
namespace f4m_142a5c070 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a5c070(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a5c070

// @f4 0x142a5c080
namespace f4m_142a5c080 {
extern uint8_t DAT_142bba830;
void* FUN_142936bcc(void*);

void* FUN_142a5c080(void) {
    return FUN_142936bcc(&DAT_142bba830);
}
}   // namespace f4m_142a5c080

// @f4 0x142a5c090
namespace f4m_142a5c090 {
extern uint8_t DAT_142bba840;
void* FUN_142936bcc(void*);

void* FUN_142a5c090(void) {
    return FUN_142936bcc(&DAT_142bba840);
}
}   // namespace f4m_142a5c090

// @f4 0x142a5c0a0
namespace f4m_142a5c0a0 {
extern uint8_t DAT_142bba850;
void* FUN_142936bcc(void*);

void* FUN_142a5c0a0(void) {
    return FUN_142936bcc(&DAT_142bba850);
}
}   // namespace f4m_142a5c0a0

// @f4 0x142a5c0b0
namespace f4m_142a5c0b0 {
extern uint8_t DAT_142bba860;
void* FUN_142936bcc(void*);

void* FUN_142a5c0b0(void) {
    return FUN_142936bcc(&DAT_142bba860);
}
}   // namespace f4m_142a5c0b0

// @f4 0x142a5c0c0
namespace f4m_142a5c0c0 {
extern uint8_t DAT_142bba870;
void* FUN_142936bcc(void*);

void* FUN_142a5c0c0(void) {
    return FUN_142936bcc(&DAT_142bba870);
}
}   // namespace f4m_142a5c0c0

// @f4 0x142a5c0d0
namespace f4m_142a5c0d0 {
extern uint8_t DAT_142bba880;
void* FUN_142936bcc(void*);

void* FUN_142a5c0d0(void) {
    return FUN_142936bcc(&DAT_142bba880);
}
}   // namespace f4m_142a5c0d0

// @f4 0x142a5c0e0
namespace f4m_142a5c0e0 {
extern unsigned char DAT_1458cd128[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba890();

void FUN_142a5c0e0()
{
    FUN_141b41ca0(DAT_1458cd128);
    FUN_142936bcc(FUN_142bba890);
}
}   // namespace f4m_142a5c0e0

// @f4 0x142a5c100
namespace f4m_142a5c100 {
extern unsigned char DAT_145a03158[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba8a0();

void FUN_142a5c100()
{
    FUN_141b41ca0(DAT_145a03158);
    FUN_142936bcc(FUN_142bba8a0);
}
}   // namespace f4m_142a5c100

// @f4 0x142a5c120
namespace f4m_142a5c120 {
extern unsigned char DAT_145a03150[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba8b0();

void FUN_142a5c120()
{
    FUN_141b41ca0(DAT_145a03150);
    FUN_142936bcc(FUN_142bba8b0);
}
}   // namespace f4m_142a5c120

// @f4 0x142a5c140
namespace f4m_142a5c140 {
extern unsigned char DAT_1458cd050[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba8c0();

void FUN_142a5c140()
{
    FUN_141b41ca0(DAT_1458cd050);
    FUN_142936bcc(FUN_142bba8c0);
}
}   // namespace f4m_142a5c140

// @f4 0x142a5c160
namespace f4m_142a5c160 {
extern unsigned char DAT_1458cd120[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba8d0();

void FUN_142a5c160()
{
    FUN_141b41ca0(DAT_1458cd120);
    FUN_142936bcc(FUN_142bba8d0);
}
}   // namespace f4m_142a5c160

// @f4 0x142a5c180
namespace f4m_142a5c180 {
extern unsigned char DAT_145a03160[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba8e0();

void FUN_142a5c180()
{
    FUN_141b41ca0(DAT_145a03160);
    FUN_142936bcc(FUN_142bba8e0);
}
}   // namespace f4m_142a5c180

// @f4 0x142a5c1a0
namespace f4m_142a5c1a0 {
extern unsigned char DAT_1458cd130[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba8f0();

void FUN_142a5c1a0()
{
    FUN_141b41ca0(DAT_1458cd130);
    FUN_142936bcc(FUN_142bba8f0);
}
}   // namespace f4m_142a5c1a0

// @f4 0x142a5c1c0
namespace f4m_142a5c1c0 {
extern unsigned char DAT_1458cd168[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba900();

void FUN_142a5c1c0()
{
    FUN_141b41ca0(DAT_1458cd168);
    FUN_142936bcc(FUN_142bba900);
}
}   // namespace f4m_142a5c1c0

// @f4 0x142a5c1e0
namespace f4m_142a5c1e0 {
extern unsigned char DAT_1458cd170[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba910();

void FUN_142a5c1e0()
{
    FUN_141b41ca0(DAT_1458cd170);
    FUN_142936bcc(FUN_142bba910);
}
}   // namespace f4m_142a5c1e0

// @f4 0x142a5c200
namespace f4m_142a5c200 {
extern unsigned char DAT_1458cd138[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba920();

void FUN_142a5c200()
{
    FUN_141b41ca0(DAT_1458cd138);
    FUN_142936bcc(FUN_142bba920);
}
}   // namespace f4m_142a5c200

// @f4 0x142a5c220
namespace f4m_142a5c220 {
extern unsigned char DAT_1458cd140[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba930();

void FUN_142a5c220()
{
    FUN_141b41ca0(DAT_1458cd140);
    FUN_142936bcc(FUN_142bba930);
}
}   // namespace f4m_142a5c220

// @f4 0x142a5c240
namespace f4m_142a5c240 {
extern unsigned char DAT_1458cd158[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba940();

void FUN_142a5c240()
{
    FUN_141b41ca0(DAT_1458cd158);
    FUN_142936bcc(FUN_142bba940);
}
}   // namespace f4m_142a5c240

// @f4 0x142a5c260
namespace f4m_142a5c260 {
extern unsigned char DAT_1458cd160[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba950();

void FUN_142a5c260()
{
    FUN_141b41ca0(DAT_1458cd160);
    FUN_142936bcc(FUN_142bba950);
}
}   // namespace f4m_142a5c260

// @f4 0x142a5c280
namespace f4m_142a5c280 {
extern unsigned char DAT_1458cd148[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba960();

void FUN_142a5c280()
{
    FUN_141b41ca0(DAT_1458cd148);
    FUN_142936bcc(FUN_142bba960);
}
}   // namespace f4m_142a5c280

// @f4 0x142a5c2a0
namespace f4m_142a5c2a0 {
extern unsigned char DAT_1458cd150[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bba970();

void FUN_142a5c2a0()
{
    FUN_141b41ca0(DAT_1458cd150);
    FUN_142936bcc(FUN_142bba970);
}
}   // namespace f4m_142a5c2a0

// @f4 0x142a5c2c0
namespace f4m_142a5c2c0 {
extern float DAT_145a05454;
extern float DAT_142c494e8;
extern float DAT_145a05450;

// Scales the stored value by the shared factor.
void FUN_142a5c2c0()
{
    DAT_145a05450 = DAT_142c494e8 * DAT_145a05454;
}
}   // namespace f4m_142a5c2c0

// @f4 0x142a5c2e0
namespace f4m_142a5c2e0 {
extern float DAT_14373e600;
extern float DAT_145a05454;

void FUN_142a5c2e0()
{
    DAT_145a05454 = DAT_14373e600;
}
}   // namespace f4m_142a5c2e0

// @f4 0x142a5c300
namespace f4m_142a5c300 {
extern unsigned char DAT_145a05460[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a5c300()
{
	FUN_1414a5bf0(DAT_145a05460, 0);
}
}   // namespace f4m_142a5c300

// @f4 0x142a5c310
namespace f4m_142a5c310 {
extern float DAT_14373e688;
extern float DAT_145a05470;

float FUN_142a5c310()
{
    DAT_145a05470 = 1.0f / DAT_14373e688;
    return 1.0f / DAT_14373e688;
}
}   // namespace f4m_142a5c310

// @f4 0x142a5c330
namespace f4m_142a5c330 {
extern float DAT_145a05450;
extern float DAT_145a0546c;

void FUN_142a5c330()
{
    DAT_145a0546c = DAT_145a05450;
}
}   // namespace f4m_142a5c330

// @f4 0x142a5c350
namespace f4m_142a5c350 {
extern float DAT_145a05450;
extern float DAT_145a05458;

void FUN_142a5c350()
{
    DAT_145a05458 = DAT_145a05450;
}
}   // namespace f4m_142a5c350

// @f4 0x142a5c370
namespace f4m_142a5c370 {
extern float DAT_145a05454;
extern float DAT_145a0545c;

void FUN_142a5c370()
{
    DAT_145a0545c = DAT_145a05454;
}
}   // namespace f4m_142a5c370

// @f4 0x142a5c390
namespace f4m_142a5c390 {
extern float DAT_145a05454;
extern float DAT_145a05468;

void FUN_142a5c390()
{
    DAT_145a05468 = DAT_145a05454;
}
}   // namespace f4m_142a5c390

// @f4 0x142a5c3b0
namespace f4m_142a5c3b0 {
extern const char* DAT_14373e6a8;
extern const char* DAT_14373e6c0;
extern const char* DAT_14373e6d8;
extern const char* DAT_14373e6f0;
extern int DAT_1458cea88;
extern int DAT_145a05138;
extern unsigned char DAT_142c4a2e0[];
extern unsigned char DAT_142cf2de8[];
extern unsigned char DAT_14373e6a0;
extern unsigned char DAT_14373e6b8;
extern unsigned char DAT_14373e6d0;
extern unsigned char DAT_14373e6e8;
extern unsigned char DAT_14373e700;
extern void* DAT_14373e698;
extern void* DAT_14373e6b0;
extern void* DAT_14373e6c8;
extern void* DAT_14373e6e0;
extern void* DAT_14373e6f8;
extern void* DAT_1458cea80;
extern void* DAT_145a05130;
void* FUN_142936bcc(void (*)());
void FUN_142b51ba0();
void FUN_142bb9860();

void FUN_142a5c3b0()
{
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05130 = DAT_142cf2de8;
        DAT_145a05138 = DAT_145a05138 | 1;
        FUN_142936bcc(FUN_142bb9860);
    }
    DAT_14373e6a0 = 1;
    DAT_14373e6a8 = "SuspiciousOf";
    DAT_14373e698 = &DAT_145a05130;
    if ((DAT_1458cea88 & 1) == 0)
    {
        DAT_1458cea88 = DAT_1458cea88 | 1;
        DAT_1458cea80 = DAT_142c4a2e0;
        FUN_142936bcc(FUN_142b51ba0);
    }
    DAT_14373e6b8 = 0;
    DAT_14373e6b0 = &DAT_1458cea80;
    DAT_14373e6c0 = "WarnOnlyArea";
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05130 = DAT_142cf2de8;
        DAT_145a05138 = DAT_145a05138 | 1;
        FUN_142936bcc(FUN_142bb9860);
    }
    DAT_14373e6c8 = &DAT_145a05130;
    DAT_14373e6d0 = 0;
    DAT_14373e6d8 = "ImmediateAttackArea";
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05130 = DAT_142cf2de8;
        DAT_145a05138 = DAT_145a05138 | 1;
        FUN_142936bcc(FUN_142bb9860);
    }
    DAT_14373e6e0 = &DAT_145a05130;
    DAT_14373e6e8 = 0;
    DAT_14373e6f0 = "WarnFromLoc";
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05130 = DAT_142cf2de8;
        DAT_145a05138 = DAT_145a05138 | 1;
        FUN_142936bcc(FUN_142bb9860);
    }
    DAT_14373e6f8 = &DAT_145a05130;
    DAT_14373e700 = 0;
}
}   // namespace f4m_142a5c3b0

// @f4 0x142a5c530
namespace f4m_142a5c530 {
extern const char* DAT_14373e628;
extern const char* DAT_14373e640;
extern const char* DAT_14373e658;
extern const char* DAT_14373e670;
extern int DAT_1458cd1d0;
extern int DAT_1458cea88;
extern int DAT_145a05138;
extern unsigned char DAT_142c49cf0[];
extern unsigned char DAT_142c4a2e0[];
extern unsigned char DAT_142cf2de8[];
extern unsigned char DAT_14373e620;
extern unsigned char DAT_14373e638;
extern unsigned char DAT_14373e650;
extern unsigned char DAT_14373e668;
extern unsigned char DAT_14373e680;
extern void* DAT_14373e618;
extern void* DAT_14373e630;
extern void* DAT_14373e648;
extern void* DAT_14373e660;
extern void* DAT_14373e678;
extern void* DAT_1458cd1c8;
extern void* DAT_1458cea80;
extern void* DAT_145a05130;
void* FUN_142936bcc(void (*)());
void FUN_142b519e0();
void FUN_142b51ba0();
void FUN_142bb9860();

void FUN_142a5c530()
{
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05138 |= 1;
        DAT_145a05130 = DAT_142cf2de8;
        FUN_142936bcc(FUN_142bb9860);
    }
    DAT_14373e620 = 1;
    DAT_14373e628 = "SuspiciousOf";
    DAT_14373e618 = &DAT_145a05130;
    if ((DAT_1458cea88 & 1) == 0)
    {
        DAT_1458cea88 = DAT_1458cea88 | 1;
        DAT_1458cea80 = DAT_142c4a2e0;
        FUN_142936bcc(FUN_142b51ba0);
    }
    DAT_14373e638 = 0;
    DAT_14373e630 = &DAT_1458cea80;
    DAT_14373e640 = "WarnOnlyRadius";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1c8 = DAT_142c49cf0;
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_14373e650 = 0;
    DAT_14373e648 = &DAT_1458cd1c8;
    DAT_14373e658 = "ImmediateAttackRadius";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1c8 = DAT_142c49cf0;
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_14373e660 = &DAT_1458cd1c8;
    DAT_14373e668 = 0;
    DAT_14373e670 = "WarnFromLoc";
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05138 |= 1;
        DAT_145a05130 = DAT_142cf2de8;
        FUN_142936bcc(FUN_142bb9860);
    }
    DAT_14373e678 = &DAT_145a05130;
    DAT_14373e680 = 0;
}
}   // namespace f4m_142a5c530

// @f4 0x142a5c6c0
namespace f4m_142a5c6c0 {
extern float DAT_145a05470;
extern float DAT_145a05490;
extern float DAT_145a05494;
extern float DAT_145a05498;

void FUN_142a5c6c0()
{
	DAT_145a05490 = DAT_145a05470;
	DAT_145a05494 = DAT_145a05470;
	DAT_145a05498 = DAT_145a05470;
}
}   // namespace f4m_142a5c6c0

// @f4 0x142a5c6f0
namespace f4m_142a5c6f0 {
extern float DAT_14373e688;
extern float DAT_145a05480;
extern float DAT_145a05484;
extern float DAT_145a05488;

void FUN_142a5c6f0()
{
	DAT_145a05480 = DAT_14373e688;
	DAT_145a05484 = DAT_14373e688;
	DAT_145a05488 = DAT_14373e688;
}
}   // namespace f4m_142a5c6f0

// @f4 0x142a5c720
namespace f4m_142a5c720 {
extern unsigned char DAT_1438cd038[];
void FUN_142bba9a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a5c720() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bba9a0);
}
}   // namespace f4m_142a5c720

// @f4 0x142a5c750
namespace f4m_142a5c750 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a5c750(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a5c750

// @f4 0x142a5c760
namespace f4m_142a5c760 {
extern uint8_t DAT_142bbaa00;
void* FUN_142936bcc(void*);

void* FUN_142a5c760(void) {
    return FUN_142936bcc(&DAT_142bbaa00);
}
}   // namespace f4m_142a5c760

// @f4 0x142a5c770
namespace f4m_142a5c770 {
extern uint8_t DAT_142bbaa10;
void* FUN_142936bcc(void*);

void* FUN_142a5c770(void) {
    return FUN_142936bcc(&DAT_142bbaa10);
}
}   // namespace f4m_142a5c770

// @f4 0x142a5c780
namespace f4m_142a5c780 {
extern uint8_t DAT_142bbaa20;
void* FUN_142936bcc(void*);

void* FUN_142a5c780(void) {
    return FUN_142936bcc(&DAT_142bbaa20);
}
}   // namespace f4m_142a5c780

// @f4 0x142a5c790
namespace f4m_142a5c790 {
extern uint8_t DAT_142bbaa30;
void* FUN_142936bcc(void*);

void* FUN_142a5c790(void) {
    return FUN_142936bcc(&DAT_142bbaa30);
}
}   // namespace f4m_142a5c790

// @f4 0x142a5c7a0
namespace f4m_142a5c7a0 {
extern unsigned char DAT_1458cd128[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbaa40();

void FUN_142a5c7a0()
{
    FUN_141b41ca0(DAT_1458cd128);
    FUN_142936bcc(FUN_142bbaa40);
}
}   // namespace f4m_142a5c7a0

// @f4 0x142a5c7c0
namespace f4m_142a5c7c0 {
extern unsigned char DAT_145a03168[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbaa50();

void FUN_142a5c7c0()
{
    FUN_141b41ca0(DAT_145a03168);
    FUN_142936bcc(FUN_142bbaa50);
}
}   // namespace f4m_142a5c7c0

// @f4 0x142a5c7e0
namespace f4m_142a5c7e0 {
extern unsigned char DAT_1458cd120[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbaa60();

void FUN_142a5c7e0()
{
    FUN_141b41ca0(DAT_1458cd120);
    FUN_142936bcc(FUN_142bbaa60);
}
}   // namespace f4m_142a5c7e0

// @f4 0x142a5c800
namespace f4m_142a5c800 {
extern unsigned char DAT_145a03170[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbaa70();

void FUN_142a5c800()
{
    FUN_141b41ca0(DAT_145a03170);
    FUN_142936bcc(FUN_142bbaa70);
}
}   // namespace f4m_142a5c800

// @f4 0x142a5c820
namespace f4m_142a5c820 {
extern unsigned char DAT_1458cd130[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbaa80();

void FUN_142a5c820()
{
    FUN_141b41ca0(DAT_1458cd130);
    FUN_142936bcc(FUN_142bbaa80);
}
}   // namespace f4m_142a5c820

// @f4 0x142a5c840
namespace f4m_142a5c840 {
extern unsigned char DAT_1458cd168[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbaa90();

void FUN_142a5c840()
{
    FUN_141b41ca0(DAT_1458cd168);
    FUN_142936bcc(FUN_142bbaa90);
}
}   // namespace f4m_142a5c840

// @f4 0x142a5c860
namespace f4m_142a5c860 {
extern unsigned char DAT_1458cd170[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbaaa0();

void FUN_142a5c860()
{
    FUN_141b41ca0(DAT_1458cd170);
    FUN_142936bcc(FUN_142bbaaa0);
}
}   // namespace f4m_142a5c860

// @f4 0x142a5c880
namespace f4m_142a5c880 {
extern unsigned char DAT_1458cd138[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbaab0();

void FUN_142a5c880()
{
    FUN_141b41ca0(DAT_1458cd138);
    FUN_142936bcc(FUN_142bbaab0);
}
}   // namespace f4m_142a5c880

// @f4 0x142a5c8a0
namespace f4m_142a5c8a0 {
extern unsigned char DAT_1458cd140[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbaac0();

void FUN_142a5c8a0()
{
    FUN_141b41ca0(DAT_1458cd140);
    FUN_142936bcc(FUN_142bbaac0);
}
}   // namespace f4m_142a5c8a0

// @f4 0x142a5c8c0
namespace f4m_142a5c8c0 {
// Global object built at startup; only its address is used here.
struct GlobalObject
{
    uint64_t objectData;
};

extern GlobalObject DAT_1458cd158;

void FUN_141b41ca0(GlobalObject* object);
int FUN_142936bcc(void (*function)());
void DAT_142bbaad0();

// Startup initializer: constructs the global object and registers its teardown to run at exit.
void FUN_142a5c8c0()
{
    FUN_141b41ca0(&DAT_1458cd158);
    FUN_142936bcc(DAT_142bbaad0);
}
}   // namespace f4m_142a5c8c0

// @f4 0x142a5c8e0
namespace f4m_142a5c8e0 {
extern unsigned char DAT_1458cd160[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbaae0();

void FUN_142a5c8e0()
{
    FUN_141b41ca0(DAT_1458cd160);
    FUN_142936bcc(FUN_142bbaae0);
}
}   // namespace f4m_142a5c8e0

// @f4 0x142a5c900
namespace f4m_142a5c900 {
extern unsigned char DAT_1458cd148[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbaaf0();

void FUN_142a5c900()
{
    FUN_141b41ca0(DAT_1458cd148);
    FUN_142936bcc(FUN_142bbaaf0);
}
}   // namespace f4m_142a5c900

// @f4 0x142a5c920
namespace f4m_142a5c920 {
extern unsigned char DAT_1458cd150[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbab00();

void FUN_142a5c920()
{
    FUN_141b41ca0(DAT_1458cd150);
    FUN_142936bcc(FUN_142bbab00);
}
}   // namespace f4m_142a5c920

// @f4 0x142a5c940
namespace f4m_142a5c940 {
extern float DAT_145a054c4;
extern float DAT_142c494e8;
extern float DAT_145a054c0;

void FUN_142a5c940()
{
	DAT_145a054c0 = DAT_142c494e8 * DAT_145a054c4;
}
}   // namespace f4m_142a5c940

// @f4 0x142a5c960
namespace f4m_142a5c960 {
extern float DAT_14373ec50;
extern float DAT_145a054c4;

void FUN_142a5c960()
{
    DAT_145a054c4 = DAT_14373ec50;
}
}   // namespace f4m_142a5c960

// @f4 0x142a5c980
namespace f4m_142a5c980 {
extern unsigned char DAT_145a054d0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a5c980()
{
	FUN_1414a5bf0(DAT_145a054d0, 0);
}
}   // namespace f4m_142a5c980

// @f4 0x142a5c990
namespace f4m_142a5c990 {
extern float DAT_14373ecb4;
extern float DAT_145a054e0;

float FUN_142a5c990()
{
    DAT_145a054e0 = 1.0f / DAT_14373ecb4;
    return 1.0f / DAT_14373ecb4;
}
}   // namespace f4m_142a5c990

// @f4 0x142a5c9b0
namespace f4m_142a5c9b0 {
extern float DAT_145a054c0;
extern float DAT_145a054dc;

void FUN_142a5c9b0()
{
    DAT_145a054dc = DAT_145a054c0;
}
}   // namespace f4m_142a5c9b0

// @f4 0x142a5c9d0
namespace f4m_142a5c9d0 {
extern float DAT_145a054c0;
extern float DAT_145a054c8;

void FUN_142a5c9d0()
{
    DAT_145a054c8 = DAT_145a054c0;
}
}   // namespace f4m_142a5c9d0

// @f4 0x142a5c9f0
namespace f4m_142a5c9f0 {
extern float DAT_145a054c4;
extern float DAT_145a054cc;

void FUN_142a5c9f0()
{
    DAT_145a054cc = DAT_145a054c4;
}
}   // namespace f4m_142a5c9f0

// @f4 0x142a5ca10
namespace f4m_142a5ca10 {
extern float DAT_145a054c4;
extern float DAT_145a054d8;

void FUN_142a5ca10()
{
    DAT_145a054d8 = DAT_145a054c4;
}
}   // namespace f4m_142a5ca10

// @f4 0x142a5ca30
namespace f4m_142a5ca30 {
extern const char* DAT_14373ec78;
extern const char* DAT_14373ec90;
extern int DAT_145a05138;
extern unsigned char DAT_142cf2de8[];
extern unsigned char DAT_14373ec70;
extern unsigned char DAT_14373ec88;
extern unsigned char DAT_14373eca0;
extern void* DAT_14373ec68;
extern void* DAT_14373ec80;
extern void* DAT_14373ec98;
extern void* DAT_145a05130;
void* FUN_142936bcc(void (*)());
void FUN_142bb9860();

void FUN_142a5ca30()
{
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05130 = DAT_142cf2de8;
        DAT_145a05138 = DAT_145a05138 | 1;
        FUN_142936bcc(FUN_142bb9860);
    }
    DAT_14373ec70 = 0;
    DAT_14373ec68 = &DAT_145a05130;
    DAT_14373ec78 = "Hold Preferred Location";
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05130 = DAT_142cf2de8;
        DAT_145a05138 = DAT_145a05138 | 1;
        FUN_142936bcc(FUN_142bb9860);
    }
    DAT_14373ec80 = &DAT_145a05130;
    DAT_14373ec88 = 0;
    DAT_14373ec90 = "Hold Until Engaged Location";
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05130 = DAT_142cf2de8;
        DAT_145a05138 = DAT_145a05138 | 1;
        FUN_142936bcc(FUN_142bb9860);
    }
    DAT_14373ec98 = &DAT_145a05130;
    DAT_14373eca0 = 0;
}
}   // namespace f4m_142a5ca30

// @f4 0x142a5cb10
namespace f4m_142a5cb10 {
extern float DAT_145a054e0;
extern float DAT_145a05500;
extern float DAT_145a05504;
extern float DAT_145a05508;

void FUN_142a5cb10()
{
	DAT_145a05500 = DAT_145a054e0;
	DAT_145a05504 = DAT_145a054e0;
	DAT_145a05508 = DAT_145a054e0;
}
}   // namespace f4m_142a5cb10

// @f4 0x142a5cb40
namespace f4m_142a5cb40 {
extern float DAT_14373ecb4;
extern float DAT_145a054f0;
extern float DAT_145a054f4;
extern float DAT_145a054f8;

void FUN_142a5cb40()
{
	DAT_145a054f0 = DAT_14373ecb4;
	DAT_145a054f4 = DAT_14373ecb4;
	DAT_145a054f8 = DAT_14373ecb4;
}
}   // namespace f4m_142a5cb40

// @f4 0x142a5cb70
namespace f4m_142a5cb70 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbab20();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a5cb70() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbab20);
}
}   // namespace f4m_142a5cb70

// @f4 0x142a5cba0
namespace f4m_142a5cba0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a5cba0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a5cba0

// @f4 0x142a5cbb0
namespace f4m_142a5cbb0 {
extern uint8_t DAT_142bbab80;
void* FUN_142936bcc(void*);

void* FUN_142a5cbb0(void) {
    return FUN_142936bcc(&DAT_142bbab80);
}
}   // namespace f4m_142a5cbb0

// @f4 0x142a5cbc0
namespace f4m_142a5cbc0 {
extern uint8_t DAT_142bbab90;
void* FUN_142936bcc(void*);

void* FUN_142a5cbc0(void) {
    return FUN_142936bcc(&DAT_142bbab90);
}
}   // namespace f4m_142a5cbc0

// @f4 0x142a5cbd0
namespace f4m_142a5cbd0 {
void FUN_142bbaba0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a5cbd0()
{
    FUN_142936bcc(FUN_142bbaba0);
}
}   // namespace f4m_142a5cbd0

// @f4 0x142a5cbe0
namespace f4m_142a5cbe0 {
extern uint8_t DAT_142bbabb0;
void* FUN_142936bcc(void*);

void* FUN_142a5cbe0(void) {
    return FUN_142936bcc(&DAT_142bbabb0);
}
}   // namespace f4m_142a5cbe0

// @f4 0x142a5cbf0
namespace f4m_142a5cbf0 {
extern unsigned char DAT_1458cd128[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbabc0();

void FUN_142a5cbf0()
{
    FUN_141b41ca0(DAT_1458cd128);
    FUN_142936bcc(FUN_142bbabc0);
}
}   // namespace f4m_142a5cbf0

// @f4 0x142a5cc10
namespace f4m_142a5cc10 {
extern unsigned char DAT_145a03178[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbabd0();

void FUN_142a5cc10()
{
    FUN_141b41ca0(DAT_145a03178);
    FUN_142936bcc(FUN_142bbabd0);
}
}   // namespace f4m_142a5cc10

// @f4 0x142a5cc30
namespace f4m_142a5cc30 {
extern unsigned char DAT_1458cd050[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbabe0();

void FUN_142a5cc30()
{
    FUN_141b41ca0(DAT_1458cd050);
    FUN_142936bcc(FUN_142bbabe0);
}
}   // namespace f4m_142a5cc30

// @f4 0x142a5cc50
namespace f4m_142a5cc50 {
extern unsigned char DAT_1458cd120[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbabf0();

void FUN_142a5cc50()
{
    FUN_141b41ca0(DAT_1458cd120);
    FUN_142936bcc(FUN_142bbabf0);
}
}   // namespace f4m_142a5cc50

// @f4 0x142a5cc70
namespace f4m_142a5cc70 {
extern unsigned char DAT_145a03180[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbac00();

void FUN_142a5cc70()
{
    FUN_141b41ca0(DAT_145a03180);
    FUN_142936bcc(FUN_142bbac00);
}
}   // namespace f4m_142a5cc70

// @f4 0x142a5cc90
namespace f4m_142a5cc90 {
extern unsigned char DAT_1458cd130[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbac10();

void FUN_142a5cc90()
{
    FUN_141b41ca0(DAT_1458cd130);
    FUN_142936bcc(FUN_142bbac10);
}
}   // namespace f4m_142a5cc90

// @f4 0x142a5ccb0
namespace f4m_142a5ccb0 {
extern unsigned char DAT_1458cd168[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbac20();

void FUN_142a5ccb0()
{
    FUN_141b41ca0(DAT_1458cd168);
    FUN_142936bcc(FUN_142bbac20);
}
}   // namespace f4m_142a5ccb0

// @f4 0x142a5ccd0
namespace f4m_142a5ccd0 {
extern unsigned char DAT_1458cd170[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbac30();

void FUN_142a5ccd0()
{
    FUN_141b41ca0(DAT_1458cd170);
    FUN_142936bcc(FUN_142bbac30);
}
}   // namespace f4m_142a5ccd0

// @f4 0x142a5ccf0
namespace f4m_142a5ccf0 {
extern unsigned char DAT_1458cd138[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbac40();

void FUN_142a5ccf0()
{
    FUN_141b41ca0(DAT_1458cd138);
    FUN_142936bcc(FUN_142bbac40);
}
}   // namespace f4m_142a5ccf0

// @f4 0x142a5cd10
namespace f4m_142a5cd10 {
extern unsigned char DAT_1458cd140[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbac50();

void FUN_142a5cd10()
{
    FUN_141b41ca0(DAT_1458cd140);
    FUN_142936bcc(FUN_142bbac50);
}
}   // namespace f4m_142a5cd10

// @f4 0x142a5cd30
namespace f4m_142a5cd30 {
extern unsigned char DAT_1458cd158[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbac60();

void FUN_142a5cd30()
{
    FUN_141b41ca0(DAT_1458cd158);
    FUN_142936bcc(FUN_142bbac60);
}
}   // namespace f4m_142a5cd30

// @f4 0x142a5cd50
namespace f4m_142a5cd50 {
extern unsigned char DAT_1458cd160[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbac70();

void FUN_142a5cd50()
{
    FUN_141b41ca0(DAT_1458cd160);
    FUN_142936bcc(FUN_142bbac70);
}
}   // namespace f4m_142a5cd50

// @f4 0x142a5cd70
namespace f4m_142a5cd70 {
extern unsigned char DAT_1458cd148[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbac80();

void FUN_142a5cd70()
{
    FUN_141b41ca0(DAT_1458cd148);
    FUN_142936bcc(FUN_142bbac80);
}
}   // namespace f4m_142a5cd70

// @f4 0x142a5cd90
namespace f4m_142a5cd90 {
extern unsigned char DAT_1458cd150[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bbac90();

void FUN_142a5cd90()
{
    FUN_141b41ca0(DAT_1458cd150);
    FUN_142936bcc(FUN_142bbac90);
}
}   // namespace f4m_142a5cd90

// @f4 0x142a5cdb0
namespace f4m_142a5cdb0 {
extern float DAT_145a05524;
extern float DAT_142c494e8;
extern float DAT_145a05520;

void FUN_142a5cdb0()
{
	DAT_145a05520 = DAT_142c494e8 * DAT_145a05524;
}
}   // namespace f4m_142a5cdb0

// @f4 0x142a5cdd0
namespace f4m_142a5cdd0 {
extern float DAT_14373ef2c;
extern float DAT_145a05524;

void FUN_142a5cdd0()
{
    DAT_145a05524 = DAT_14373ef2c;
}
}   // namespace f4m_142a5cdd0

// @f4 0x142a5cdf0
namespace f4m_142a5cdf0 {
extern unsigned char DAT_145a05530[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a5cdf0()
{
	FUN_1414a5bf0(DAT_145a05530, 0);
}
}   // namespace f4m_142a5cdf0

// @f4 0x142a5ce00
namespace f4m_142a5ce00 {
extern float DAT_14373ef90;
extern float DAT_145a05540;

float FUN_142a5ce00()
{
    DAT_145a05540 = 1.0f / DAT_14373ef90;
    return 1.0f / DAT_14373ef90;
}
}   // namespace f4m_142a5ce00

// @f4 0x142a5ce20
namespace f4m_142a5ce20 {
extern float DAT_145a05520;
extern float DAT_145a0553c;

void FUN_142a5ce20()
{
    DAT_145a0553c = DAT_145a05520;
}
}   // namespace f4m_142a5ce20

// @f4 0x142a5ce40
namespace f4m_142a5ce40 {
extern float DAT_145a05520;
extern float DAT_145a05528;

void FUN_142a5ce40()
{
    DAT_145a05528 = DAT_145a05520;
}
}   // namespace f4m_142a5ce40

// @f4 0x142a5ce60
namespace f4m_142a5ce60 {
extern float DAT_145a05524;
extern float DAT_145a0552c;

void FUN_142a5ce60()
{
    DAT_145a0552c = DAT_145a05524;
}
}   // namespace f4m_142a5ce60

// @f4 0x142a5ce80
namespace f4m_142a5ce80 {
extern float DAT_145a05524;
extern float DAT_145a05538;

void FUN_142a5ce80()
{
    DAT_145a05538 = DAT_145a05524;
}
}   // namespace f4m_142a5ce80

// @f4 0x142a5cea0
namespace f4m_142a5cea0 {
extern const char* DAT_14373ef48;
extern int DAT_1458cd1d0;
extern int DAT_145a05138;
extern unsigned char DAT_142c49cf0[];
extern unsigned char DAT_142cf2de8[];
extern unsigned char DAT_14373ef40;
extern unsigned char DAT_14373ef58;
extern void* DAT_14373ef38;
extern void* DAT_14373ef50;
extern void* DAT_1458cd1c8;
extern void* DAT_145a05130;
void* FUN_142936bcc(void (*)());
void FUN_142b519e0();
void FUN_142bb9860();

void* FUN_142a5cea0()
{
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05138 = DAT_145a05138 | 1;
        DAT_145a05130 = DAT_142cf2de8;
        FUN_142936bcc(FUN_142bb9860);
    }
    DAT_14373ef40 = 1;
    DAT_14373ef38 = &DAT_145a05130;
    DAT_14373ef48 = "Height";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        DAT_1458cd1c8 = DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_14373ef58 = 1;
    DAT_14373ef50 = &DAT_1458cd1c8;
    return &DAT_1458cd1c8;
}
}   // namespace f4m_142a5cea0

// @f4 0x142a5cf40
namespace f4m_142a5cf40 {
extern float DAT_145a05540;
extern float DAT_145a05560;
extern float DAT_145a05564;
extern float DAT_145a05568;

void FUN_142a5cf40()
{
    const float value = DAT_145a05540;
    DAT_145a05560 = value;
    DAT_145a05564 = value;
    DAT_145a05568 = value;
}
}   // namespace f4m_142a5cf40

// @f4 0x142a5cf70
namespace f4m_142a5cf70 {
extern float DAT_14373ef90;
extern float DAT_145a05550;
extern float DAT_145a05554;
extern float DAT_145a05558;

void FUN_142a5cf70()
{
	DAT_145a05550 = DAT_14373ef90;
	DAT_145a05554 = DAT_14373ef90;
	DAT_145a05558 = DAT_14373ef90;
}
}   // namespace f4m_142a5cf70

// @f4 0x142a5cfa0
namespace f4m_142a5cfa0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbacb0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a5cfa0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbacb0);
}
}   // namespace f4m_142a5cfa0

// @f4 0x142a5cfd0
namespace f4m_142a5cfd0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a5cfd0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a5cfd0

// @f4 0x142a5cfe0
namespace f4m_142a5cfe0 {
extern uint8_t DAT_142bbad10;
void* FUN_142936bcc(void*);

void* FUN_142a5cfe0(void) {
    return FUN_142936bcc(&DAT_142bbad10);
}
}   // namespace f4m_142a5cfe0

// @f4 0x142a5cff0
namespace f4m_142a5cff0 {
void FUN_142bbad20();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a5cff0()
{
    FUN_142936bcc(FUN_142bbad20);
}
}   // namespace f4m_142a5cff0

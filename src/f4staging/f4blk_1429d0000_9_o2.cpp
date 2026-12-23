// src/f4staging/f4blk_1429d0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x1429d9020
namespace f4m_1429d9020 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d9020(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d9020

// @f4 0x1429d9030
namespace f4m_1429d9030 {
extern uint8_t DAT_142b70120;
void* FUN_142936bcc(void*);

void* FUN_1429d9030(void) {
    return FUN_142936bcc(&DAT_142b70120);
}
}   // namespace f4m_1429d9030

// @f4 0x1429d9040
namespace f4m_1429d9040 {
extern uint8_t DAT_142b70130;
void* FUN_142936bcc(void*);

void* FUN_1429d9040(void) {
    return FUN_142936bcc(&DAT_142b70130);
}
}   // namespace f4m_1429d9040

// @f4 0x1429d9050
namespace f4m_1429d9050 {
extern uint8_t DAT_142b70140;
void* FUN_142936bcc(void*);

void* FUN_1429d9050(void) {
    return FUN_142936bcc(&DAT_142b70140);
}
}   // namespace f4m_1429d9050

// @f4 0x1429d9060
namespace f4m_1429d9060 {
extern float DAT_1459db5d8;
extern float DAT_142c494e8;
extern float DAT_1459db5e4;

void FUN_1429d9060()
{
	DAT_1459db5e4 = DAT_142c494e8 * DAT_1459db5d8;
}
}   // namespace f4m_1429d9060

// @f4 0x1429d9080
namespace f4m_1429d9080 {
extern float DAT_143717f60;
extern float DAT_1459db5d8;

void FUN_1429d9080()
{
    DAT_1459db5d8 = DAT_143717f60;
}
}   // namespace f4m_1429d9080

// @f4 0x1429d90a0
namespace f4m_1429d90a0 {
extern char DAT_1459db5d0;
extern void FUN_1414a5bf0(void*, int);

void FUN_1429d90a0()
{
    FUN_1414a5bf0(&DAT_1459db5d0, 0);
}
}   // namespace f4m_1429d90a0

// @f4 0x1429d90b0
namespace f4m_1429d90b0 {
extern float DAT_143717f94;
extern float DAT_1459db5ec;

float FUN_1429d90b0()
{
    DAT_1459db5ec = 1.0f / DAT_143717f94;
    return 1.0f / DAT_143717f94;
}
}   // namespace f4m_1429d90b0

// @f4 0x1429d90d0
namespace f4m_1429d90d0 {
extern float DAT_1459db5e4;
extern float DAT_1459db5e8;

void FUN_1429d90d0()
{
    DAT_1459db5e8 = DAT_1459db5e4;
}
}   // namespace f4m_1429d90d0

// @f4 0x1429d9160
namespace f4m_1429d9160 {
extern float DAT_1459db5d8;
extern float DAT_1459db5dc;

void FUN_1429d9160()
{
    DAT_1459db5dc = DAT_1459db5d8;
}
}   // namespace f4m_1429d9160

// @f4 0x1429d9180
namespace f4m_1429d9180 {
extern float DAT_1459db5d8;
extern float DAT_1459db5e0;

void FUN_1429d9180()
{
    DAT_1459db5e0 = DAT_1459db5d8;
}
}   // namespace f4m_1429d9180

// @f4 0x1429d91a0
namespace f4m_1429d91a0 {
extern float DAT_1459db5ec;
extern float DAT_1459db600;
extern float DAT_1459db604;
extern float DAT_1459db608;

void FUN_1429d91a0()
{
	DAT_1459db600 = DAT_1459db5ec;
	DAT_1459db604 = DAT_1459db5ec;
	DAT_1459db608 = DAT_1459db5ec;
}
}   // namespace f4m_1429d91a0

// @f4 0x1429d91d0
namespace f4m_1429d91d0 {
extern float DAT_143717f94;
extern float DAT_1459db5f0;
extern float DAT_1459db5f4;
extern float DAT_1459db5f8;

void FUN_1429d91d0()
{
	DAT_1459db5f0 = DAT_143717f94;
	DAT_1459db5f4 = DAT_143717f94;
	DAT_1459db5f8 = DAT_143717f94;
}
}   // namespace f4m_1429d91d0

// @f4 0x1429d9200
namespace f4m_1429d9200 {
extern unsigned char DAT_1438cd038[];
void FUN_142b70190();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d9200() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b70190);
}
}   // namespace f4m_1429d9200

// @f4 0x1429d9230
namespace f4m_1429d9230 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d9230(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d9230

// @f4 0x1429d9240
namespace f4m_1429d9240 {
extern uint8_t DAT_142b701f0;
void* FUN_142936bcc(void*);

void* FUN_1429d9240(void) {
    return FUN_142936bcc(&DAT_142b701f0);
}
}   // namespace f4m_1429d9240

// @f4 0x1429d9250
namespace f4m_1429d9250 {
extern uint8_t DAT_142b70200;
void* FUN_142936bcc(void*);

void* FUN_1429d9250(void) {
    return FUN_142936bcc(&DAT_142b70200);
}
}   // namespace f4m_1429d9250

// @f4 0x1429d9260
namespace f4m_1429d9260 {
extern uint8_t DAT_142b70210;
void* FUN_142936bcc(void*);

void* FUN_1429d9260(void) {
    return FUN_142936bcc(&DAT_142b70210);
}
}   // namespace f4m_1429d9260

// @f4 0x1429d9270
namespace f4m_1429d9270 {
extern uint8_t DAT_142b70220;
void* FUN_142936bcc(void*);

void* FUN_1429d9270(void) {
    return FUN_142936bcc(&DAT_142b70220);
}
}   // namespace f4m_1429d9270

// @f4 0x1429d9280
namespace f4m_1429d9280 {
extern uint8_t DAT_142b70230;
void* FUN_142936bcc(void*);

void* FUN_1429d9280(void) {
    return FUN_142936bcc(&DAT_142b70230);
}
}   // namespace f4m_1429d9280

// @f4 0x1429d9290
namespace f4m_1429d9290 {
extern uint8_t DAT_142b70240;
void* FUN_142936bcc(void*);

void* FUN_1429d9290(void) {
    return FUN_142936bcc(&DAT_142b70240);
}
}   // namespace f4m_1429d9290

// @f4 0x1429d92a0
namespace f4m_1429d92a0 {
extern float DAT_1459db620;
extern float DAT_142c494e8;
extern float DAT_1459db61c;

void FUN_1429d92a0()
{
    DAT_1459db61c = DAT_142c494e8 * DAT_1459db620;
}
}   // namespace f4m_1429d92a0

// @f4 0x1429d92c0
namespace f4m_1429d92c0 {
extern float DAT_1437181a0;
extern float DAT_1459db620;

void FUN_1429d92c0()
{
    DAT_1459db620 = DAT_1437181a0;
}
}   // namespace f4m_1429d92c0

// @f4 0x1429d92e0
namespace f4m_1429d92e0 {
extern unsigned char DAT_1459db610[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d92e0()
{
	FUN_1414a5bf0(DAT_1459db610, 0);
}
}   // namespace f4m_1429d92e0

// @f4 0x1429d92f0
namespace f4m_1429d92f0 {
extern float DAT_1437181b0;
extern float DAT_1459db618;

float FUN_1429d92f0()
{
    DAT_1459db618 = 1.0f / DAT_1437181b0;
    return 1.0f / DAT_1437181b0;
}
}   // namespace f4m_1429d92f0

// @f4 0x1429d9310
namespace f4m_1429d9310 {
extern float DAT_1459db61c;
extern float DAT_1459db630;

void FUN_1429d9310()
{
    DAT_1459db630 = DAT_1459db61c;
}
}   // namespace f4m_1429d9310

// @f4 0x1429d9330
namespace f4m_1429d9330 {
extern float DAT_1459db61c;
extern float DAT_1459db624;

void FUN_1429d9330()
{
    DAT_1459db624 = DAT_1459db61c;
}
}   // namespace f4m_1429d9330

// @f4 0x1429d9350
namespace f4m_1429d9350 {
extern float DAT_1459db620;
extern float DAT_1459db628;

void FUN_1429d9350()
{
    DAT_1459db628 = DAT_1459db620;
}
}   // namespace f4m_1429d9350

// @f4 0x1429d9370
namespace f4m_1429d9370 {
extern float DAT_1459db620;
extern float DAT_1459db62c;

void FUN_1429d9370()
{
    DAT_1459db62c = DAT_1459db620;
}
}   // namespace f4m_1429d9370

// @f4 0x1429d9390
namespace f4m_1429d9390 {
extern float DAT_1459db618;
extern float DAT_1459db650;
extern float DAT_1459db654;
extern float DAT_1459db658;

void FUN_1429d9390()
{
	DAT_1459db650 = DAT_1459db618;
	DAT_1459db654 = DAT_1459db618;
	DAT_1459db658 = DAT_1459db618;
}
}   // namespace f4m_1429d9390

// @f4 0x1429d93c0
namespace f4m_1429d93c0 {
extern float DAT_1437181b0;
extern float DAT_1459db640;
extern float DAT_1459db644;
extern float DAT_1459db648;

void FUN_1429d93c0()
{
	DAT_1459db640 = DAT_1437181b0;
	DAT_1459db644 = DAT_1437181b0;
	DAT_1459db648 = DAT_1437181b0;
}
}   // namespace f4m_1429d93c0

// @f4 0x1429d93f0
namespace f4m_1429d93f0 {
struct HandleTarget;

struct HandleEntry
{
    HandleTarget* target;
    uint32_t generation;
};

extern HandleEntry DAT_1438cd038[0x200000];
void FUN_142b70250();
int FUN_142936bcc(void (*cleanup)());

void FUN_1429d93f0()
{
    int remaining = 0x1fffff;
    HandleEntry* entry = DAT_1438cd038;
    do
    {
        entry->target = 0;
        ++entry;
    } while (--remaining >= 0);
    FUN_142936bcc(FUN_142b70250);
}
}   // namespace f4m_1429d93f0

// @f4 0x1429d9420
namespace f4m_1429d9420 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d9420(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d9420

// @f4 0x1429d9430
namespace f4m_1429d9430 {
extern uint8_t DAT_142b702b0;
void* FUN_142936bcc(void*);

void* FUN_1429d9430(void) {
    return FUN_142936bcc(&DAT_142b702b0);
}
}   // namespace f4m_1429d9430

// @f4 0x1429d9440
namespace f4m_1429d9440 {
extern uint8_t DAT_142b702c0;
void* FUN_142936bcc(void*);

void* FUN_1429d9440(void) {
    return FUN_142936bcc(&DAT_142b702c0);
}
}   // namespace f4m_1429d9440

// @f4 0x1429d9450
namespace f4m_1429d9450 {
extern uint8_t DAT_142b702d0;
void* FUN_142936bcc(void*);

void* FUN_1429d9450(void) {
    return FUN_142936bcc(&DAT_142b702d0);
}
}   // namespace f4m_1429d9450

// @f4 0x1429d9460
namespace f4m_1429d9460 {
extern uint8_t DAT_142b702e0;
void* FUN_142936bcc(void*);

void* FUN_1429d9460(void) {
    return FUN_142936bcc(&DAT_142b702e0);
}
}   // namespace f4m_1429d9460

// @f4 0x1429d9470
namespace f4m_1429d9470 {
extern uint8_t DAT_142b702f0;
void* FUN_142936bcc(void*);

void* FUN_1429d9470(void) {
    return FUN_142936bcc(&DAT_142b702f0);
}
}   // namespace f4m_1429d9470

// @f4 0x1429d9480
namespace f4m_1429d9480 {
extern uint8_t DAT_142b70300;
void* FUN_142936bcc(void*);

void* FUN_1429d9480(void) {
    return FUN_142936bcc(&DAT_142b70300);
}
}   // namespace f4m_1429d9480

// @f4 0x1429d9490
namespace f4m_1429d9490 {
extern float DAT_1459db664;
extern float DAT_142c494e8;
extern float DAT_1459db660;

void FUN_1429d9490()
{
	DAT_1459db660 = DAT_142c494e8 * DAT_1459db664;
}
}   // namespace f4m_1429d9490

// @f4 0x1429d94b0
namespace f4m_1429d94b0 {
extern float DAT_1437182b0;
extern float DAT_1459db664;

void FUN_1429d94b0()
{
    DAT_1459db664 = DAT_1437182b0;
}
}   // namespace f4m_1429d94b0

// @f4 0x1429d94d0
namespace f4m_1429d94d0 {
extern unsigned char DAT_1459db670[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d94d0()
{
	FUN_1414a5bf0(DAT_1459db670, 0);
}
}   // namespace f4m_1429d94d0

// @f4 0x1429d9540
namespace f4m_1429d9540 {
extern float DAT_1437182b8;
extern float DAT_1459db66c;

float FUN_1429d9540()
{
    DAT_1459db66c = 1.0f / DAT_1437182b8;
    return 1.0f / DAT_1437182b8;
}
}   // namespace f4m_1429d9540

// @f4 0x1429d9560
namespace f4m_1429d9560 {
extern float DAT_1459db660;
extern float DAT_1459db668;

void FUN_1429d9560()
{
    DAT_1459db668 = DAT_1459db660;
}
}   // namespace f4m_1429d9560

// @f4 0x1429d9580
namespace f4m_1429d9580 {
extern float DAT_1459db66c;
extern float DAT_1459db690;
extern float DAT_1459db694;
extern float DAT_1459db698;

void FUN_1429d9580()
{
	DAT_1459db690 = DAT_1459db66c;
	DAT_1459db694 = DAT_1459db66c;
	DAT_1459db698 = DAT_1459db66c;
}
}   // namespace f4m_1429d9580

// @f4 0x1429d95b0
namespace f4m_1429d95b0 {
extern float DAT_1437182b8;
extern float DAT_1459db680;
extern float DAT_1459db684;
extern float DAT_1459db688;

void FUN_1429d95b0()
{
	DAT_1459db680 = DAT_1437182b8;
	DAT_1459db684 = DAT_1437182b8;
	DAT_1459db688 = DAT_1437182b8;
}
}   // namespace f4m_1429d95b0

// @f4 0x1429d95e0
namespace f4m_1429d95e0 {
extern uint8_t DAT_142b70350;
void* FUN_142936bcc(void*);

void* FUN_1429d95e0(void) {
    return FUN_142936bcc(&DAT_142b70350);
}
}   // namespace f4m_1429d95e0

// @f4 0x1429d95f0
namespace f4m_1429d95f0 {
extern uint8_t DAT_142b70360;
void* FUN_142936bcc(void*);

void* FUN_1429d95f0(void) {
    return FUN_142936bcc(&DAT_142b70360);
}
}   // namespace f4m_1429d95f0

// @f4 0x1429d9600
namespace f4m_1429d9600 {
extern unsigned char DAT_1459db6d8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d9600()
{
	FUN_1414a5bf0(DAT_1459db6d8, 0);
}
}   // namespace f4m_1429d9600

// @f4 0x1429d9610
namespace f4m_1429d9610 {
extern float DAT_14371870c;
extern float DAT_1459db6d0;

float FUN_1429d9610()
{
    DAT_1459db6d0 = 1.0f / DAT_14371870c;
    return 1.0f / DAT_14371870c;
}
}   // namespace f4m_1429d9610

// @f4 0x1429d9710
namespace f4m_1429d9710 {
extern float DAT_1459db6d0;
extern float DAT_1459db6f0;
extern float DAT_1459db6f4;
extern float DAT_1459db6f8;

void FUN_1429d9710()
{
	DAT_1459db6f0 = DAT_1459db6d0;
	DAT_1459db6f4 = DAT_1459db6d0;
	DAT_1459db6f8 = DAT_1459db6d0;
}
}   // namespace f4m_1429d9710

// @f4 0x1429d9740
namespace f4m_1429d9740 {
extern float DAT_14371870c;
extern float DAT_1459db6e0;
extern float DAT_1459db6e4;
extern float DAT_1459db6e8;

void FUN_1429d9740()
{
	DAT_1459db6e0 = DAT_14371870c;
	DAT_1459db6e4 = DAT_14371870c;
	DAT_1459db6e8 = DAT_14371870c;
}
}   // namespace f4m_1429d9740

// @f4 0x1429d9770
namespace f4m_1429d9770 {
extern uint8_t DAT_142b703f0;
void* FUN_142936bcc(void*);

void* FUN_1429d9770(void) {
    return FUN_142936bcc(&DAT_142b703f0);
}
}   // namespace f4m_1429d9770

// @f4 0x1429d9780
namespace f4m_1429d9780 {
extern unsigned char DAT_1438cd038[];
void FUN_142b70400();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d9780() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b70400);
}
}   // namespace f4m_1429d9780

// @f4 0x1429d97b0
namespace f4m_1429d97b0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d97b0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d97b0

// @f4 0x1429d97c0
namespace f4m_1429d97c0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_1459db768[];
extern unsigned char DAT_1459db778[];
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, int, int);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b70460();

void FUN_1429d97c0()
{
    FUN_141b10fd0(DAT_1459db768);
    FUN_141b10d00(DAT_1459db778);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = DAT_1459db768;
        FUN_141b10d50(DAT_1459db778, &tmp, 8 + 2, 8);
    }
    FUN_142936bcc(FUN_142b70460);
}
}   // namespace f4m_1429d97c0

// @f4 0x1429d9820
namespace f4m_1429d9820 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_1459db780;
extern float DAT_1459db784;
extern float DAT_1459db788;

void FUN_1429d9820()
{
    DAT_1459db780 = DAT_145c08da0;
    DAT_1459db784 = DAT_145c08da4;
    DAT_1459db788 = DAT_145c08da8;
}
}   // namespace f4m_1429d9820

// @f4 0x1429d9860
namespace f4m_1429d9860 {
extern uint8_t DAT_142b704c0;
void* FUN_142936bcc(void*);

void* FUN_1429d9860(void) {
    return FUN_142936bcc(&DAT_142b704c0);
}
}   // namespace f4m_1429d9860

// @f4 0x1429d9870
namespace f4m_1429d9870 {
extern uint8_t DAT_142b704d0;
void* FUN_142936bcc(void*);

void* FUN_1429d9870(void) {
    return FUN_142936bcc(&DAT_142b704d0);
}
}   // namespace f4m_1429d9870

// @f4 0x1429d9880
namespace f4m_1429d9880 {
extern uint8_t DAT_142b704e0;
void* FUN_142936bcc(void*);

void* FUN_1429d9880(void) {
    return FUN_142936bcc(&DAT_142b704e0);
}
}   // namespace f4m_1429d9880

// @f4 0x1429d9890
namespace f4m_1429d9890 {
extern uint8_t DAT_142b704f0;
void* FUN_142936bcc(void*);

void* FUN_1429d9890(void) {
    return FUN_142936bcc(&DAT_142b704f0);
}
}   // namespace f4m_1429d9890

// @f4 0x1429d98a0
namespace f4m_1429d98a0 {
extern uint8_t DAT_142b70500;
void* FUN_142936bcc(void*);

void* FUN_1429d98a0(void) {
    return FUN_142936bcc(&DAT_142b70500);
}
}   // namespace f4m_1429d98a0

// @f4 0x1429d98b0
namespace f4m_1429d98b0 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_1459db790;
extern float DAT_1459db794;
extern float DAT_1459db798;

void FUN_1429d98b0()
{
    DAT_1459db790 = DAT_145c08da0;
    DAT_1459db794 = DAT_145c08da4;
    DAT_1459db798 = DAT_145c08da8;
}
}   // namespace f4m_1429d98b0

// @f4 0x1429d98f0
namespace f4m_1429d98f0 {
extern float DAT_1459db738;
extern float DAT_142c494e8;
extern float DAT_1459db744;

void FUN_1429d98f0()
{
	DAT_1459db744 = DAT_142c494e8 * DAT_1459db738;
}
}   // namespace f4m_1429d98f0

// @f4 0x1429d9910
namespace f4m_1429d9910 {
extern float DAT_14371874c;
extern float DAT_1459db738;

void FUN_1429d9910()
{
    DAT_1459db738 = DAT_14371874c;
}
}   // namespace f4m_1429d9910

// @f4 0x1429d9930
namespace f4m_1429d9930 {
extern unsigned char DAT_1459db730[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d9930()
{
	FUN_1414a5bf0(DAT_1459db730, 0);
}
}   // namespace f4m_1429d9930

// @f4 0x1429d9940
namespace f4m_1429d9940 {
extern __m128 DAT_142cbef60;
extern __m128 DAT_1459db750;

// src: REASONED; Copies the static scalar value.
void FUN_1429d9940() {
    DAT_1459db750 = DAT_142cbef60;
}
}   // namespace f4m_1429d9940

// @f4 0x1429d9950
namespace f4m_1429d9950 {
extern float DAT_1437187b0;
extern float DAT_1459db74c;

float FUN_1429d9950()
{
    DAT_1459db74c = 1.0f / DAT_1437187b0;
    return 1.0f / DAT_1437187b0;
}
}   // namespace f4m_1429d9950

// @f4 0x1429d9970
namespace f4m_1429d9970 {
extern float DAT_1459db744;
extern float DAT_1459db748;

void FUN_1429d9970()
{
    DAT_1459db748 = DAT_1459db744;
}
}   // namespace f4m_1429d9970

// @f4 0x1429d9990
namespace f4m_1429d9990 {
extern float DAT_1459db738;
extern float DAT_1459db73c;

void FUN_1429d9990()
{
    DAT_1459db73c = DAT_1459db738;
}
}   // namespace f4m_1429d9990

// @f4 0x1429d99b0
namespace f4m_1429d99b0 {
extern float DAT_1459db738;
extern float DAT_1459db740;

void FUN_1429d99b0()
{
    DAT_1459db740 = DAT_1459db738;
}
}   // namespace f4m_1429d99b0

// @f4 0x1429d99d0
namespace f4m_1429d99d0 {
void FUN_142b70510();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d99d0()
{
    FUN_142936bcc(FUN_142b70510);
}
}   // namespace f4m_1429d99d0

// @f4 0x1429d99e0
namespace f4m_1429d99e0 {
extern float DAT_1459db74c;
extern float DAT_1459db7b0;
extern float DAT_1459db7b4;
extern float DAT_1459db7b8;

void FUN_1429d99e0()
{
	DAT_1459db7b0 = DAT_1459db74c;
	DAT_1459db7b4 = DAT_1459db74c;
	DAT_1459db7b8 = DAT_1459db74c;
}
}   // namespace f4m_1429d99e0

// @f4 0x1429d9a10
namespace f4m_1429d9a10 {
extern float DAT_1437187b0;
extern float DAT_1459db7a0;
extern float DAT_1459db7a4;
extern float DAT_1459db7a8;

void FUN_1429d9a10()
{
	DAT_1459db7a0 = DAT_1437187b0;
	DAT_1459db7a4 = DAT_1437187b0;
	DAT_1459db7a8 = DAT_1437187b0;
}
}   // namespace f4m_1429d9a10

// @f4 0x1429d9a40
namespace f4m_1429d9a40 {
extern unsigned char DAT_1438cd038[];
void FUN_142b70570();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d9a40() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b70570);
}
}   // namespace f4m_1429d9a40

// @f4 0x1429d9a70
namespace f4m_1429d9a70 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d9a70(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d9a70

// @f4 0x1429d9a80
namespace f4m_1429d9a80 {
extern uint8_t DAT_142b705d0;
void* FUN_142936bcc(void*);

void* FUN_1429d9a80(void) {
    return FUN_142936bcc(&DAT_142b705d0);
}
}   // namespace f4m_1429d9a80

// @f4 0x1429d9a90
namespace f4m_1429d9a90 {
extern uint8_t DAT_142b705e0;
void* FUN_142936bcc(void*);

void* FUN_1429d9a90(void) {
    return FUN_142936bcc(&DAT_142b705e0);
}
}   // namespace f4m_1429d9a90

// @f4 0x1429d9aa0
namespace f4m_1429d9aa0 {
extern uint8_t DAT_142b705f0;
void* FUN_142936bcc(void*);

void* FUN_1429d9aa0(void) {
    return FUN_142936bcc(&DAT_142b705f0);
}
}   // namespace f4m_1429d9aa0

// @f4 0x1429d9ab0
namespace f4m_1429d9ab0 {
extern float DAT_1459db7c8;
extern float DAT_142c494e8;
extern float DAT_1459db7d4;

void FUN_1429d9ab0()
{
	DAT_1459db7d4 = DAT_142c494e8 * DAT_1459db7c8;
}
}   // namespace f4m_1429d9ab0

// @f4 0x1429d9ad0
namespace f4m_1429d9ad0 {
extern float DAT_1437187e8;
extern float DAT_1459db7c8;

void FUN_1429d9ad0()
{
    DAT_1459db7c8 = DAT_1437187e8;
}
}   // namespace f4m_1429d9ad0

// @f4 0x1429d9af0
namespace f4m_1429d9af0 {
extern unsigned char DAT_1459db7c0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d9af0()
{
	FUN_1414a5bf0(DAT_1459db7c0, 0);
}
}   // namespace f4m_1429d9af0

// @f4 0x1429d9b00
namespace f4m_1429d9b00 {
extern float DAT_142c48d60;
extern float DAT_14371881c;
extern float DAT_1459db7dc;

// Publishes the ratio of the two constants.
void FUN_1429d9b00()
{
    DAT_1459db7dc = DAT_142c48d60 / DAT_14371881c;
}
}   // namespace f4m_1429d9b00

// @f4 0x1429d9b20
namespace f4m_1429d9b20 {
extern float DAT_1459db7d4;
extern float DAT_1459db7d8;

void FUN_1429d9b20()
{
    DAT_1459db7d8 = DAT_1459db7d4;
}
}   // namespace f4m_1429d9b20

// @f4 0x1429d9b40
namespace f4m_1429d9b40 {
extern float DAT_1459db7c8;
extern float DAT_1459db7cc;

void FUN_1429d9b40()
{
    DAT_1459db7cc = DAT_1459db7c8;
}
}   // namespace f4m_1429d9b40

// @f4 0x1429d9b60
namespace f4m_1429d9b60 {
extern float DAT_1459db7c8;
extern float DAT_1459db7d0;

void FUN_1429d9b60()
{
    DAT_1459db7d0 = DAT_1459db7c8;
}
}   // namespace f4m_1429d9b60

// @f4 0x1429d9b80
namespace f4m_1429d9b80 {
extern float DAT_1459db7dc;
extern float DAT_1459db7f0;
extern float DAT_1459db7f4;
extern float DAT_1459db7f8;

void FUN_1429d9b80()
{
	DAT_1459db7f0 = DAT_1459db7dc;
	DAT_1459db7f4 = DAT_1459db7dc;
	DAT_1459db7f8 = DAT_1459db7dc;
}
}   // namespace f4m_1429d9b80

// @f4 0x1429d9bb0
namespace f4m_1429d9bb0 {
extern float DAT_14371881c;
extern float DAT_1459db7e0;
extern float DAT_1459db7e4;
extern float DAT_1459db7e8;

void FUN_1429d9bb0()
{
	DAT_1459db7e0 = DAT_14371881c;
	DAT_1459db7e4 = DAT_14371881c;
	DAT_1459db7e8 = DAT_14371881c;
}
}   // namespace f4m_1429d9bb0

// @f4 0x1429d9be0
namespace f4m_1429d9be0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b70600();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d9be0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b70600);
}
}   // namespace f4m_1429d9be0

// @f4 0x1429d9c10
namespace f4m_1429d9c10 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d9c10(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d9c10

// @f4 0x1429d9c20
namespace f4m_1429d9c20 {
extern uint8_t DAT_142b70660;
void* FUN_142936bcc(void*);

void* FUN_1429d9c20(void) {
    return FUN_142936bcc(&DAT_142b70660);
}
}   // namespace f4m_1429d9c20

// @f4 0x1429d9c30
namespace f4m_1429d9c30 {
extern uint8_t DAT_142b70670;
void* FUN_142936bcc(void*);

void* FUN_1429d9c30(void) {
    return FUN_142936bcc(&DAT_142b70670);
}
}   // namespace f4m_1429d9c30

// @f4 0x1429d9c40
namespace f4m_1429d9c40 {
extern uint8_t DAT_142b70680;
void* FUN_142936bcc(void*);

void* FUN_1429d9c40(void) {
    return FUN_142936bcc(&DAT_142b70680);
}
}   // namespace f4m_1429d9c40

// @f4 0x1429d9c50
namespace f4m_1429d9c50 {
extern float DAT_1459db80c;
extern float DAT_142c494e8;
extern float DAT_1459db818;

void FUN_1429d9c50()
{
	DAT_1459db818 = DAT_142c494e8 * DAT_1459db80c;
}
}   // namespace f4m_1429d9c50

// @f4 0x1429d9c70
namespace f4m_1429d9c70 {
extern float DAT_1437188d0;
extern float DAT_1459db80c;

void FUN_1429d9c70()
{
    DAT_1459db80c = DAT_1437188d0;
}
}   // namespace f4m_1429d9c70

// @f4 0x1429d9c90
namespace f4m_1429d9c90 {
extern unsigned char DAT_1459db800[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d9c90()
{
	FUN_1414a5bf0(DAT_1459db800, 0);
}
}   // namespace f4m_1429d9c90

// @f4 0x1429d9ca0
namespace f4m_1429d9ca0 {
extern float DAT_1437188d8;
extern float DAT_1459db808;

float FUN_1429d9ca0()
{
    DAT_1459db808 = 1.0f / DAT_1437188d8;
    return 1.0f / DAT_1437188d8;
}
}   // namespace f4m_1429d9ca0

// @f4 0x1429d9cc0
namespace f4m_1429d9cc0 {
extern float DAT_1459db818;
extern float DAT_1459db81c;

void FUN_1429d9cc0()
{
    DAT_1459db81c = DAT_1459db818;
}
}   // namespace f4m_1429d9cc0

// @f4 0x1429d9ce0
namespace f4m_1429d9ce0 {
extern float DAT_1459db80c;
extern float DAT_1459db810;

void FUN_1429d9ce0()
{
    DAT_1459db810 = DAT_1459db80c;
}
}   // namespace f4m_1429d9ce0

// @f4 0x1429d9d00
namespace f4m_1429d9d00 {
extern float DAT_1459db80c;
extern float DAT_1459db814;

void FUN_1429d9d00()
{
    DAT_1459db814 = DAT_1459db80c;
}
}   // namespace f4m_1429d9d00

// @f4 0x1429d9d20
namespace f4m_1429d9d20 {
extern float DAT_1459db808;
extern float DAT_1459db830;
extern float DAT_1459db834;
extern float DAT_1459db838;

void FUN_1429d9d20()
{
	DAT_1459db830 = DAT_1459db808;
	DAT_1459db834 = DAT_1459db808;
	DAT_1459db838 = DAT_1459db808;
}
}   // namespace f4m_1429d9d20

// @f4 0x1429d9d50
namespace f4m_1429d9d50 {
extern float DAT_1437188d8;
extern float DAT_1459db820;
extern float DAT_1459db824;
extern float DAT_1459db828;

void FUN_1429d9d50()
{
	DAT_1459db820 = DAT_1437188d8;
	DAT_1459db824 = DAT_1437188d8;
	DAT_1459db828 = DAT_1437188d8;
}
}   // namespace f4m_1429d9d50

// @f4 0x1429d9d80
namespace f4m_1429d9d80 {
extern unsigned char DAT_1438cd038[];
void FUN_142b70690();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d9d80() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b70690);
}
}   // namespace f4m_1429d9d80

// @f4 0x1429d9db0
namespace f4m_1429d9db0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d9db0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d9db0

// @f4 0x1429d9dc0
namespace f4m_1429d9dc0 {
extern uint8_t DAT_142b706f0;
void* FUN_142936bcc(void*);

void* FUN_1429d9dc0(void) {
    return FUN_142936bcc(&DAT_142b706f0);
}
}   // namespace f4m_1429d9dc0

// @f4 0x1429d9dd0
namespace f4m_1429d9dd0 {
extern uint8_t DAT_142b70700;
void* FUN_142936bcc(void*);

void* FUN_1429d9dd0(void) {
    return FUN_142936bcc(&DAT_142b70700);
}
}   // namespace f4m_1429d9dd0

// @f4 0x1429d9de0
namespace f4m_1429d9de0 {
extern uint8_t DAT_142b70710;
void* FUN_142936bcc(void*);

void* FUN_1429d9de0(void) {
    return FUN_142936bcc(&DAT_142b70710);
}
}   // namespace f4m_1429d9de0

// @f4 0x1429d9df0
namespace f4m_1429d9df0 {
extern uint8_t DAT_142b70720;
void* FUN_142936bcc(void*);

void* FUN_1429d9df0(void) {
    return FUN_142936bcc(&DAT_142b70720);
}
}   // namespace f4m_1429d9df0

// @f4 0x1429d9e00
namespace f4m_1429d9e00 {
extern uint8_t DAT_142b70730;
void* FUN_142936bcc(void*);

void* FUN_1429d9e00(void) {
    return FUN_142936bcc(&DAT_142b70730);
}
}   // namespace f4m_1429d9e00

// @f4 0x1429d9e10
namespace f4m_1429d9e10 {
extern unsigned char DAT_1459db860[];
extern unsigned char DAT_1459db870[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b70740();

void FUN_1429d9e10()
{
    FUN_141b10fd0(DAT_1459db860);
    FUN_141b10d00(DAT_1459db870);
    FUN_142936bcc(FUN_142b70740);
}
}   // namespace f4m_1429d9e10

// @f4 0x1429d9e40
namespace f4m_1429d9e40 {
extern uint8_t DAT_142b70750;
void* FUN_142936bcc(void*);

void* FUN_1429d9e40(void) {
    return FUN_142936bcc(&DAT_142b70750);
}
}   // namespace f4m_1429d9e40

// @f4 0x1429d9e50
namespace f4m_1429d9e50 {
extern float DAT_1459db844;
extern float DAT_142c494e8;
extern float DAT_1459db858;

void FUN_1429d9e50()
{
	DAT_1459db858 = DAT_142c494e8 * DAT_1459db844;
}
}   // namespace f4m_1429d9e50

// @f4 0x1429d9e70
namespace f4m_1429d9e70 {
extern float DAT_143718910;
extern float DAT_1459db844;

void FUN_1429d9e70()
{
    DAT_1459db844 = DAT_143718910;
}
}   // namespace f4m_1429d9e70

// @f4 0x1429d9e90
namespace f4m_1429d9e90 {
extern unsigned char DAT_1459db848[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d9e90()
{
	FUN_1414a5bf0(DAT_1459db848, 0);
}
}   // namespace f4m_1429d9e90

// @f4 0x1429d9ea0
namespace f4m_1429d9ea0 {
extern int DAT_1459db87c;

void FUN_1429d9ea0()
{
    DAT_1459db87c = 0;
}
}   // namespace f4m_1429d9ea0

// @f4 0x1429d9eb0
namespace f4m_1429d9eb0 {
extern float DAT_143718918;
extern float DAT_1459db840;

float FUN_1429d9eb0()
{
    DAT_1459db840 = 1.0f / DAT_143718918;
    return 1.0f / DAT_143718918;
}
}   // namespace f4m_1429d9eb0

// @f4 0x1429d9ed0
namespace f4m_1429d9ed0 {
extern float DAT_1459db858;
extern float DAT_1459db85c;

void FUN_1429d9ed0()
{
    DAT_1459db85c = DAT_1459db858;
}
}   // namespace f4m_1429d9ed0

// @f4 0x1429d9ef0
namespace f4m_1429d9ef0 {
extern float DAT_1459db844;
extern float DAT_1459db850;

void FUN_1429d9ef0()
{
    DAT_1459db850 = DAT_1459db844;
}
}   // namespace f4m_1429d9ef0

// @f4 0x1429d9f10
namespace f4m_1429d9f10 {
extern float DAT_1459db844;
extern float DAT_1459db854;

void FUN_1429d9f10()
{
    DAT_1459db854 = DAT_1459db844;
}
}   // namespace f4m_1429d9f10

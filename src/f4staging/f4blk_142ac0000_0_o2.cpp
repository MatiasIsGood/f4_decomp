// src/f4staging/f4blk_142ac0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ac0000
namespace f4m_142ac0000 {
extern unsigned char DAT_145ada480[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac0000()
{
	FUN_1414a5bf0(DAT_145ada480, 0);
}
}   // namespace f4m_142ac0000

// @f4 0x142ac0010
namespace f4m_142ac0010 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeUsePotion {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeUsePotion DAT_145ada4a8;
// vtable of CombatBehaviorTreeUsePotion (src: RTTI)
extern const void* const DAT_142d796c0[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142bed770();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "UsePotion": dynamic initializer of the global CombatBehaviorTreeUsePotion
void InitCombatBehaviorTreeUsePotion()
{
    FUN_1410c9500(&DAT_145ada4a8, "UsePotion");
    DAT_145ada4a8.vtable = DAT_142d796c0;
    FUN_142936bcc(DAT_142bed770);
}
}   // namespace f4m_142ac0010

// @f4 0x142ac0050
namespace f4m_142ac0050 {
extern float DAT_1437efa04;
extern float DAT_145ada49c;

float FUN_142ac0050()
{
    DAT_145ada49c = 1.0f / DAT_1437efa04;
    return 1.0f / DAT_1437efa04;
}
}   // namespace f4m_142ac0050

// @f4 0x142ac0070
namespace f4m_142ac0070 {
extern float DAT_145ada494;
extern float DAT_145ada498;

void FUN_142ac0070()
{
    DAT_145ada498 = DAT_145ada494;
}
}   // namespace f4m_142ac0070

// @f4 0x142ac0090
namespace f4m_142ac0090 {
extern float DAT_145ada494;
extern float DAT_145ada4a0;

void FUN_142ac0090()
{
    DAT_145ada4a0 = DAT_145ada494;
}
}   // namespace f4m_142ac0090

// @f4 0x142ac00b0
namespace f4m_142ac00b0 {
extern float DAT_145ada488;
extern float DAT_145ada48c;

void FUN_142ac00b0()
{
    DAT_145ada48c = DAT_145ada488;
}
}   // namespace f4m_142ac00b0

// @f4 0x142ac00d0
namespace f4m_142ac00d0 {
extern float DAT_145ada488;
extern float DAT_145ada490;

void FUN_142ac00d0()
{
    DAT_145ada490 = DAT_145ada488;
}
}   // namespace f4m_142ac00d0

// @f4 0x142ac00f0
namespace f4m_142ac00f0 {
extern float DAT_145ada49c;
extern float DAT_145ada4d0;
extern float DAT_145ada4d4;
extern float DAT_145ada4d8;

void FUN_142ac00f0()
{
	DAT_145ada4d0 = DAT_145ada49c;
	DAT_145ada4d4 = DAT_145ada49c;
	DAT_145ada4d8 = DAT_145ada49c;
}
}   // namespace f4m_142ac00f0

// @f4 0x142ac0120
namespace f4m_142ac0120 {
extern float DAT_1437efa04;
extern float DAT_145ada4c0;
extern float DAT_145ada4c4;
extern float DAT_145ada4c8;

void FUN_142ac0120()
{
	DAT_145ada4c0 = DAT_1437efa04;
	DAT_145ada4c4 = DAT_1437efa04;
	DAT_145ada4c8 = DAT_1437efa04;
}
}   // namespace f4m_142ac0120

// @f4 0x142ac0150
namespace f4m_142ac0150 {
extern unsigned char DAT_1438cd038[];
void FUN_142bed790();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac0150() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bed790);
}
}   // namespace f4m_142ac0150

// @f4 0x142ac0180
namespace f4m_142ac0180 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac0180()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac0180

// @f4 0x142ac0190
namespace f4m_142ac0190 {
void FUN_142936bcc(void (*)());
void FUN_142bed7f0();

void FUN_142ac0190()
{
    FUN_142936bcc(FUN_142bed7f0);
}
}   // namespace f4m_142ac0190

// @f4 0x142ac01a0
namespace f4m_142ac01a0 {
void FUN_142936bcc(void (*)());
void FUN_142bed800();

void FUN_142ac01a0()
{
    FUN_142936bcc(FUN_142bed800);
}
}   // namespace f4m_142ac01a0

// @f4 0x142ac01b0
namespace f4m_142ac01b0 {
void FUN_142936bcc(void (*)());
void FUN_142bed810();

void FUN_142ac01b0()
{
    FUN_142936bcc(FUN_142bed810);
}
}   // namespace f4m_142ac01b0

// @f4 0x142ac01c0
namespace f4m_142ac01c0 {
void FUN_142936bcc(void (*)());
void FUN_142bed820();

void FUN_142ac01c0()
{
    FUN_142936bcc(FUN_142bed820);
}
}   // namespace f4m_142ac01c0

// @f4 0x142ac01d0
namespace f4m_142ac01d0 {
extern uint32_t DAT_145a594e0;
extern uint32_t DAT_145a5ccec;

void FUN_142ac01d0()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a5ccec = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142ac01d0

// @f4 0x142ac01f0
namespace f4m_142ac01f0 {
extern float DAT_145ada4f0;
extern float DAT_142c494e8;
extern float DAT_145ada4fc;

void FUN_142ac01f0()
{
	DAT_145ada4fc = DAT_142c494e8 * DAT_145ada4f0;
}
}   // namespace f4m_142ac01f0

// @f4 0x142ac0210
namespace f4m_142ac0210 {
extern float DAT_1437efd24;
extern float DAT_145ada4f0;

void FUN_142ac0210()
{
    DAT_145ada4f0 = DAT_1437efd24;
}
}   // namespace f4m_142ac0210

// @f4 0x142ac0230
namespace f4m_142ac0230 {
extern float DAT_145ada4f0;
extern float DAT_142c4b1b8;
extern float DAT_145ada510;

void FUN_142ac0230()
{
	DAT_145ada510 = DAT_142c4b1b8 * DAT_145ada4f0;
}
}   // namespace f4m_142ac0230

// @f4 0x142ac0250
namespace f4m_142ac0250 {
extern unsigned char DAT_145ada508[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac0250()
{
	FUN_1414a5bf0(DAT_145ada508, 0);
}
}   // namespace f4m_142ac0250

// @f4 0x142ac0260
namespace f4m_142ac0260 {
extern float DAT_1437efd5c;
extern float DAT_145ada504;

float FUN_142ac0260()
{
    DAT_145ada504 = 1.0f / DAT_1437efd5c;
    return 1.0f / DAT_1437efd5c;
}
}   // namespace f4m_142ac0260

// @f4 0x142ac0280
namespace f4m_142ac0280 {
extern float DAT_145ada4fc;
extern float DAT_145ada500;

void FUN_142ac0280()
{
    DAT_145ada500 = DAT_145ada4fc;
}
}   // namespace f4m_142ac0280

// @f4 0x142ac02a0
namespace f4m_142ac02a0 {
extern float DAT_145ada4f0;
extern float DAT_145ada4f4;

void FUN_142ac02a0()
{
    DAT_145ada4f4 = DAT_145ada4f0;
}
}   // namespace f4m_142ac02a0

// @f4 0x142ac02c0
namespace f4m_142ac02c0 {
extern float DAT_145ada4f0;
extern float DAT_145ada4f8;

void FUN_142ac02c0()
{
    DAT_145ada4f8 = DAT_145ada4f0;
}
}   // namespace f4m_142ac02c0

// @f4 0x142ac02e0
namespace f4m_142ac02e0 {
struct RuntimeRegistry;

extern RuntimeRegistry DAT_145ada518;
extern void FUN_1411e08c0(RuntimeRegistry* registry);
extern void FUN_142bed830();
extern int FUN_142936bcc(void (*cleanup)());

int FUN_142ac02e0() {
    FUN_1411e08c0(&DAT_145ada518);
    return FUN_142936bcc(FUN_142bed830);
}
}   // namespace f4m_142ac02e0

// @f4 0x142ac0300
namespace f4m_142ac0300 {
extern float DAT_145ada504;
extern float DAT_145ada530;
extern float DAT_145ada534;
extern float DAT_145ada538;

void FUN_142ac0300()
{
	DAT_145ada530 = DAT_145ada504;
	DAT_145ada534 = DAT_145ada504;
	DAT_145ada538 = DAT_145ada504;
}
}   // namespace f4m_142ac0300

// @f4 0x142ac0330
namespace f4m_142ac0330 {
extern float DAT_1437efd5c;
extern float DAT_145ada520;
extern float DAT_145ada524;
extern float DAT_145ada528;

void FUN_142ac0330()
{
	DAT_145ada520 = DAT_1437efd5c;
	DAT_145ada524 = DAT_1437efd5c;
	DAT_145ada528 = DAT_1437efd5c;
}
}   // namespace f4m_142ac0330

// @f4 0x142ac0360
namespace f4m_142ac0360 {
extern unsigned char DAT_1438cd038[];
void FUN_142bed840();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac0360() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bed840);
}
}   // namespace f4m_142ac0360

// @f4 0x142ac0390
namespace f4m_142ac0390 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac0390()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac0390

// @f4 0x142ac03a0
namespace f4m_142ac03a0 {
void FUN_142936bcc(void (*)());
void FUN_142bed8a0();

void FUN_142ac03a0()
{
    FUN_142936bcc(FUN_142bed8a0);
}
}   // namespace f4m_142ac03a0

// @f4 0x142ac03b0
namespace f4m_142ac03b0 {
void FUN_142936bcc(void (*)());
void FUN_142bed8b0();

void FUN_142ac03b0()
{
    FUN_142936bcc(FUN_142bed8b0);
}
}   // namespace f4m_142ac03b0

// @f4 0x142ac03c0
namespace f4m_142ac03c0 {
void FUN_142936bcc(void (*)());
void FUN_142bed8c0();

void FUN_142ac03c0()
{
    FUN_142936bcc(FUN_142bed8c0);
}
}   // namespace f4m_142ac03c0

// @f4 0x142ac03d0
namespace f4m_142ac03d0 {
extern uint32_t DAT_145a594e0;
extern uint32_t DAT_145a5d178;

void FUN_142ac03d0()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a5d178 = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142ac03d0

// @f4 0x142ac03f0
namespace f4m_142ac03f0 {
extern float DAT_145ada540;
extern float DAT_142c494e8;
extern float DAT_145ada54c;

void FUN_142ac03f0()
{
	DAT_145ada54c = DAT_142c494e8 * DAT_145ada540;
}
}   // namespace f4m_142ac03f0

// @f4 0x142ac0410
namespace f4m_142ac0410 {
extern float DAT_1437effbc;
extern float DAT_145ada540;

void FUN_142ac0410()
{
    DAT_145ada540 = DAT_1437effbc;
}
}   // namespace f4m_142ac0410

// @f4 0x142ac0430
namespace f4m_142ac0430 {
extern unsigned char DAT_145ada558[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac0430()
{
	FUN_1414a5bf0(DAT_145ada558, 0);
}
}   // namespace f4m_142ac0430

// @f4 0x142ac04a0
namespace f4m_142ac04a0 {
extern float DAT_1437efff8;
extern float DAT_145ada554;

float FUN_142ac04a0()
{
    DAT_145ada554 = 1.0f / DAT_1437efff8;
    return 1.0f / DAT_1437efff8;
}
}   // namespace f4m_142ac04a0

// @f4 0x142ac04c0
namespace f4m_142ac04c0 {
extern float DAT_145ada54c;
extern float DAT_145ada550;

void FUN_142ac04c0()
{
    DAT_145ada550 = DAT_145ada54c;
}
}   // namespace f4m_142ac04c0

// @f4 0x142ac04e0
namespace f4m_142ac04e0 {
extern float DAT_145ada540;
extern float DAT_145ada544;

void FUN_142ac04e0()
{
    DAT_145ada544 = DAT_145ada540;
}
}   // namespace f4m_142ac04e0

// @f4 0x142ac0500
namespace f4m_142ac0500 {
extern float DAT_145ada540;
extern float DAT_145ada548;

void FUN_142ac0500()
{
    DAT_145ada548 = DAT_145ada540;
}
}   // namespace f4m_142ac0500

// @f4 0x142ac0520
namespace f4m_142ac0520 {
extern float DAT_145ada554;
extern float DAT_145ada570;
extern float DAT_145ada574;
extern float DAT_145ada578;

void FUN_142ac0520()
{
	DAT_145ada570 = DAT_145ada554;
	DAT_145ada574 = DAT_145ada554;
	DAT_145ada578 = DAT_145ada554;
}
}   // namespace f4m_142ac0520

// @f4 0x142ac0550
namespace f4m_142ac0550 {
extern float DAT_1437efff8;
extern float DAT_145ada560;
extern float DAT_145ada564;
extern float DAT_145ada568;

void FUN_142ac0550()
{
	DAT_145ada560 = DAT_1437efff8;
	DAT_145ada564 = DAT_1437efff8;
	DAT_145ada568 = DAT_1437efff8;
}
}   // namespace f4m_142ac0550

// @f4 0x142ac0580
namespace f4m_142ac0580 {
extern unsigned char DAT_1438cd038[];
void FUN_142bed910();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac0580() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bed910);
}
}   // namespace f4m_142ac0580

// @f4 0x142ac05b0
namespace f4m_142ac05b0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac05b0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac05b0

// @f4 0x142ac05c0
namespace f4m_142ac05c0 {
void FUN_142936bcc(void (*)());
void FUN_142bed970();

void FUN_142ac05c0()
{
    FUN_142936bcc(FUN_142bed970);
}
}   // namespace f4m_142ac05c0

// @f4 0x142ac05d0
namespace f4m_142ac05d0 {
void FUN_142936bcc(void (*)());
void FUN_142bed980();

void FUN_142ac05d0()
{
    FUN_142936bcc(FUN_142bed980);
}
}   // namespace f4m_142ac05d0

// @f4 0x142ac05e0
namespace f4m_142ac05e0 {
void FUN_142936bcc(void (*)());
void FUN_142bed990();

void FUN_142ac05e0()
{
    FUN_142936bcc(FUN_142bed990);
}
}   // namespace f4m_142ac05e0

// @f4 0x142ac05f0
namespace f4m_142ac05f0 {
extern float DAT_145ada580;
extern float DAT_142c494e8;
extern float DAT_145ada58c;

void FUN_142ac05f0()
{
	DAT_145ada58c = DAT_142c494e8 * DAT_145ada580;
}
}   // namespace f4m_142ac05f0

// @f4 0x142ac0610
namespace f4m_142ac0610 {
extern float DAT_1437f00ec;
extern float DAT_145ada580;

void FUN_142ac0610()
{
    DAT_145ada580 = DAT_1437f00ec;
}
}   // namespace f4m_142ac0610

// @f4 0x142ac0630
namespace f4m_142ac0630 {
extern unsigned char DAT_145ada598[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac0630()
{
	FUN_1414a5bf0(DAT_145ada598, 0);
}
}   // namespace f4m_142ac0630

// @f4 0x142ac0640
namespace f4m_142ac0640 {
extern float DAT_1437f0128;
extern float DAT_145ada594;

float FUN_142ac0640()
{
    DAT_145ada594 = 1.0f / DAT_1437f0128;
    return 1.0f / DAT_1437f0128;
}
}   // namespace f4m_142ac0640

// @f4 0x142ac0660
namespace f4m_142ac0660 {
extern float DAT_145ada58c;
extern float DAT_145ada590;

void FUN_142ac0660()
{
    DAT_145ada590 = DAT_145ada58c;
}
}   // namespace f4m_142ac0660

// @f4 0x142ac0680
namespace f4m_142ac0680 {
extern float DAT_145ada580;
extern float DAT_145ada584;

void FUN_142ac0680()
{
    DAT_145ada584 = DAT_145ada580;
}
}   // namespace f4m_142ac0680

// @f4 0x142ac06a0
namespace f4m_142ac06a0 {
extern float DAT_145ada580;
extern float DAT_145ada588;

void FUN_142ac06a0()
{
    DAT_145ada588 = DAT_145ada580;
}
}   // namespace f4m_142ac06a0

// @f4 0x142ac06c0
namespace f4m_142ac06c0 {
extern float DAT_145ada594;
extern float DAT_145ada5b0;
extern float DAT_145ada5b4;
extern float DAT_145ada5b8;

void FUN_142ac06c0()
{
	DAT_145ada5b0 = DAT_145ada594;
	DAT_145ada5b4 = DAT_145ada594;
	DAT_145ada5b8 = DAT_145ada594;
}
}   // namespace f4m_142ac06c0

// @f4 0x142ac06f0
namespace f4m_142ac06f0 {
extern float DAT_1437f0128;
extern float DAT_145ada5a0;
extern float DAT_145ada5a4;
extern float DAT_145ada5a8;

void FUN_142ac06f0()
{
	DAT_145ada5a0 = DAT_1437f0128;
	DAT_145ada5a4 = DAT_1437f0128;
	DAT_145ada5a8 = DAT_1437f0128;
}
}   // namespace f4m_142ac06f0

// @f4 0x142ac0720
namespace f4m_142ac0720 {
extern unsigned char DAT_1438cd038[];
void FUN_142bed9a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac0720() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bed9a0);
}
}   // namespace f4m_142ac0720

// @f4 0x142ac0750
namespace f4m_142ac0750 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac0750()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac0750

// @f4 0x142ac0760
namespace f4m_142ac0760 {
void FUN_142936bcc(void (*)());
void FUN_142beda00();

void FUN_142ac0760()
{
    FUN_142936bcc(FUN_142beda00);
}
}   // namespace f4m_142ac0760

// @f4 0x142ac0770
namespace f4m_142ac0770 {
void FUN_142936bcc(void (*)());
void FUN_142beda10();

void FUN_142ac0770()
{
    FUN_142936bcc(FUN_142beda10);
}
}   // namespace f4m_142ac0770

// @f4 0x142ac0780
namespace f4m_142ac0780 {
void FUN_142936bcc(void (*)());
void FUN_142beda20();

void FUN_142ac0780()
{
    FUN_142936bcc(FUN_142beda20);
}
}   // namespace f4m_142ac0780

// @f4 0x142ac0790
namespace f4m_142ac0790 {
extern float DAT_145ada5c0;
extern float DAT_142c494e8;
extern float DAT_145ada5cc;

void FUN_142ac0790()
{
	DAT_145ada5cc = DAT_142c494e8 * DAT_145ada5c0;
}
}   // namespace f4m_142ac0790

// @f4 0x142ac07b0
namespace f4m_142ac07b0 {
extern float DAT_1437f0134;
extern float DAT_145ada5c0;

void FUN_142ac07b0()
{
    DAT_145ada5c0 = DAT_1437f0134;
}
}   // namespace f4m_142ac07b0

// @f4 0x142ac07d0
namespace f4m_142ac07d0 {
extern unsigned char DAT_145ada5d8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac07d0()
{
	FUN_1414a5bf0(DAT_145ada5d8, 0);
}
}   // namespace f4m_142ac07d0

// @f4 0x142ac07e0
namespace f4m_142ac07e0 {
extern int DAT_145ada654;
extern int DAT_145ada650;
extern unsigned char DAT_145ada5e8[];
void FUN_1411f1b30(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142beda30();

void FUN_142ac07e0()
{
    if ((DAT_145ada654 & 1) == 0)
    {
        DAT_145ada654 = DAT_145ada654 | 1;
        int local = 0;
        FUN_141b10470(&local, "CombatPathingRequestAdapter", 0, 0);
        DAT_145ada650 = local;
    }
    FUN_1411f1b30(DAT_145ada5e8, DAT_145ada650);
    FUN_142936bcc(FUN_142beda30);
}
}   // namespace f4m_142ac07e0

// @f4 0x142ac0850
namespace f4m_142ac0850 {
extern int DAT_145ada658;
extern int DAT_145ada65c;
extern unsigned char DAT_145ada5f0[];
void FUN_1411f1bf0(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142beda40();

void FUN_142ac0850()
{
    int value;
    {
        int tmp;
        if ((DAT_145ada65c & 1) == 0)
        {
            tmp = 0;
            DAT_145ada65c = DAT_145ada65c | 1;
            FUN_141b10470(&tmp, "CombatPathingRequestMultiGoal", 0, 0);
            DAT_145ada658 = tmp;
            value = tmp;
        }
        else
        {
            value = DAT_145ada658;
        }
    }
    FUN_1411f1bf0(DAT_145ada5f0, value);
    FUN_142936bcc(FUN_142beda40);
}
}   // namespace f4m_142ac0850

// @f4 0x142ac08c0
namespace f4m_142ac08c0 {
extern int DAT_145ada658;
extern int DAT_145ada65c;
extern unsigned char DAT_145ada600[];
void FUN_1411f19b0(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142beda50();

void FUN_142ac08c0()
{
    int value;
    {
        int tmp;
        if ((DAT_145ada65c & 1) == 0)
        {
            tmp = 0;
            DAT_145ada65c = DAT_145ada65c | 1;
            FUN_141b10470(&tmp, "CombatPathingRequestMultiGoal", 0, 0);
            DAT_145ada658 = tmp;
            value = tmp;
        }
        else
        {
            value = DAT_145ada658;
        }
    }
    FUN_1411f19b0(DAT_145ada600, value);
    FUN_142936bcc(FUN_142beda50);
}
}   // namespace f4m_142ac08c0

// @f4 0x142ac0930
namespace f4m_142ac0930 {
// The cached name id and its one-time-init state.  src: reasoned name
extern "C" int DAT_145ada648;
extern "C" unsigned int DAT_145ada64c;

// The table the id is registered in.  src: reasoned name
extern "C" char DAT_145ada5e0[];

// The request name and the name record's address.  src: string in the executable
extern "C" char DAT_142d7a3c8[];  // "CombatPathingRequestStandard"
extern "C" char DAT_142beda60[];

// Resolves a named request id.  src: reasoned name
extern "C" void FUN_141b10470(int* aOut, const char* aName, unsigned int aFlags, unsigned int aMode);

// Registers the id in the table.  src: reasoned name
extern "C" void FUN_1411f1cb0(void* aTable, int aId);

// The registration entry point.  src: reasoned name
extern "C" void FUN_142936bcc(void* aName);

// Registers the standard combat-pathing request.
// src: reasoned name
void FUN_142ac0930()
{
    int id;
    if ((DAT_145ada64c & 1) == 0)
    {
        DAT_145ada64c |= 1;
        int value = 0;
        FUN_141b10470(&value, DAT_142d7a3c8, 0, 0);
        DAT_145ada648 = value;
        id = value;
    }
    else
    {
        id = DAT_145ada648;
    }

    FUN_1411f1cb0(DAT_145ada5e0, id);
    FUN_142936bcc(DAT_142beda60);
}
}   // namespace f4m_142ac0930

// @f4 0x142ac09a0
namespace f4m_142ac09a0 {
extern int DAT_145ada648;
extern int DAT_145ada64c;
extern unsigned char DAT_145ada5f8[];
void FUN_1411f1a70(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142beda70();

void FUN_142ac09a0()
{
    int value;
    {
        int tmp;
        if ((DAT_145ada64c & 1) == 0)
        {
            tmp = 0;
            DAT_145ada64c = DAT_145ada64c | 1;
            FUN_141b10470(&tmp, "CombatPathingRequestStandard", 0, 0);
            DAT_145ada648 = tmp;
            value = tmp;
        }
        else
        {
            value = DAT_145ada648;
        }
    }
    FUN_1411f1a70(DAT_145ada5f8, value);
    FUN_142936bcc(FUN_142beda70);
}
}   // namespace f4m_142ac09a0

// @f4 0x142ac0a10
namespace f4m_142ac0a10 {
extern float DAT_1437f0170;
extern float DAT_145ada5d4;

float FUN_142ac0a10()
{
    DAT_145ada5d4 = 1.0f / DAT_1437f0170;
    return 1.0f / DAT_1437f0170;
}
}   // namespace f4m_142ac0a10

// @f4 0x142ac0a30
namespace f4m_142ac0a30 {
extern float DAT_145ada5cc;
extern float DAT_145ada5d0;

void FUN_142ac0a30()
{
    DAT_145ada5d0 = DAT_145ada5cc;
}
}   // namespace f4m_142ac0a30

// @f4 0x142ac0a50
namespace f4m_142ac0a50 {
extern float DAT_145ada5c0;
extern float DAT_145ada5c4;

void FUN_142ac0a50()
{
    DAT_145ada5c4 = DAT_145ada5c0;
}
}   // namespace f4m_142ac0a50

// @f4 0x142ac0a70
namespace f4m_142ac0a70 {
extern float DAT_145ada5c0;
extern float DAT_145ada5c8;

void FUN_142ac0a70()
{
    DAT_145ada5c8 = DAT_145ada5c0;
}
}   // namespace f4m_142ac0a70

// @f4 0x142ac0a90
namespace f4m_142ac0a90 {
extern unsigned char DAT_145ada610[];
void FUN_1411f14b0(void*);
void FUN_142936bcc(void (*)());
void FUN_142beda80();

void FUN_142ac0a90()
{
    FUN_1411f14b0(DAT_145ada610);
    FUN_142936bcc(FUN_142beda80);
}
}   // namespace f4m_142ac0a90

// @f4 0x142ac0ab0
namespace f4m_142ac0ab0 {
extern unsigned char DAT_145ada608[];
void FUN_1411f15a0(void*);
void FUN_142936bcc(void (*)());
void FUN_142beda90();

void FUN_142ac0ab0()
{
    FUN_1411f15a0(DAT_145ada608);
    FUN_142936bcc(FUN_142beda90);
}
}   // namespace f4m_142ac0ab0

// @f4 0x142ac0ad0
namespace f4m_142ac0ad0 {
extern float DAT_145ada5d4;
extern float DAT_145ada630;
extern float DAT_145ada634;
extern float DAT_145ada638;

void FUN_142ac0ad0()
{
	DAT_145ada630 = DAT_145ada5d4;
	DAT_145ada634 = DAT_145ada5d4;
	DAT_145ada638 = DAT_145ada5d4;
}
}   // namespace f4m_142ac0ad0

// @f4 0x142ac0b00
namespace f4m_142ac0b00 {
extern float DAT_1437f0170;
extern float DAT_145ada620;
extern float DAT_145ada624;
extern float DAT_145ada628;

void FUN_142ac0b00()
{
	DAT_145ada620 = DAT_1437f0170;
	DAT_145ada624 = DAT_1437f0170;
	DAT_145ada628 = DAT_1437f0170;
}
}   // namespace f4m_142ac0b00

// @f4 0x142ac0b30
namespace f4m_142ac0b30 {
extern unsigned char DAT_1438cd038[];
void FUN_142bedaa0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac0b30() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bedaa0);
}
}   // namespace f4m_142ac0b30

// @f4 0x142ac0b60
namespace f4m_142ac0b60 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac0b60()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac0b60

// @f4 0x142ac0b70
namespace f4m_142ac0b70 {
void FUN_142936bcc(void (*)());
void FUN_142bedb00();

void FUN_142ac0b70()
{
    FUN_142936bcc(FUN_142bedb00);
}
}   // namespace f4m_142ac0b70

// @f4 0x142ac0b80
namespace f4m_142ac0b80 {
void FUN_142936bcc(void (*)());
void FUN_142bedb10();

void FUN_142ac0b80()
{
    FUN_142936bcc(FUN_142bedb10);
}
}   // namespace f4m_142ac0b80

// @f4 0x142ac0b90
namespace f4m_142ac0b90 {
void FUN_142936bcc(void (*)());
void FUN_142bedb20();

void FUN_142ac0b90()
{
    FUN_142936bcc(FUN_142bedb20);
}
}   // namespace f4m_142ac0b90

// @f4 0x142ac0ba0
namespace f4m_142ac0ba0 {
extern uint32_t DAT_145a594e0;
extern uint32_t DAT_145a5d178;

void FUN_142ac0ba0()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a5d178 = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142ac0ba0

// @f4 0x142ac0bc0
namespace f4m_142ac0bc0 {
extern float DAT_145ada670;
extern float DAT_142c494e8;
extern float DAT_145ada67c;

void FUN_142ac0bc0()
{
	DAT_145ada67c = DAT_142c494e8 * DAT_145ada670;
}
}   // namespace f4m_142ac0bc0

// @f4 0x142ac0be0
namespace f4m_142ac0be0 {
extern float DAT_1437f1004;
extern float DAT_145ada670;

void FUN_142ac0be0()
{
    DAT_145ada670 = DAT_1437f1004;
}
}   // namespace f4m_142ac0be0

// @f4 0x142ac0c00
namespace f4m_142ac0c00 {
extern float DAT_145ada670;
extern float DAT_142c66a6c;
extern float DAT_145ada910;

void FUN_142ac0c00()
{
	DAT_145ada910 = DAT_142c66a6c * DAT_145ada670;
}
}   // namespace f4m_142ac0c00

// @f4 0x142ac0c20
namespace f4m_142ac0c20 {
extern unsigned char DAT_145ada688[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac0c20()
{
	FUN_1414a5bf0(DAT_145ada688, 0);
}
}   // namespace f4m_142ac0c20

// @f4 0x142ac0c30
namespace f4m_142ac0c30 {
uint32_t FUN_1409bba50();
void FUN_1412083c0(void* object, uint32_t value);
int FUN_142936bcc(void (*handler)());
void FUN_142bedb30();

extern char DAT_145ada8a8;

// Static initializer: constructs the global object from the current value and registers its exit-time destructor.
void FUN_142ac0c30()
{
    FUN_1412083c0(&DAT_145ada8a8, FUN_1409bba50());
    FUN_142936bcc(FUN_142bedb30);
}
}   // namespace f4m_142ac0c30

// @f4 0x142ac0c60
namespace f4m_142ac0c60 {
struct StaticSlot {
    void* vtable;
};

int FUN_141224e10();
void FUN_141208480(StaticSlot* slot, int value);
void FUN_141208240(StaticSlot* slot, int value);
void FUN_141205080(StaticSlot* slot);
int FUN_142936bcc(void (*callback)());
void FUN_142bedb40();

extern StaticSlot DAT_145ada8e0;
extern StaticSlot DAT_145ada8e8;
extern StaticSlot DAT_145ada8f0;
extern StaticSlot DAT_145ada8f8;
extern StaticSlot DAT_145ada900;
extern StaticSlot DAT_145ada908;
extern char DAT_142d7de98;
extern char DAT_142d7deb8;
extern char DAT_142d7ded0;
extern char DAT_142d7def0;
extern char DAT_142d7df10;
extern char DAT_142d7df30;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void FUN_142ac0c60() {
    FUN_141208480(&DAT_145ada8e0, FUN_141224e10());
    FUN_141208240(&DAT_145ada8e8, FUN_141224e10());
    FUN_141205080(&DAT_145ada8f0);
    DAT_145ada8e0.vtable = &DAT_142d7de98;
    DAT_145ada8e8.vtable = &DAT_142d7deb8;
    DAT_145ada8f0.vtable = &DAT_142d7ded0;
    DAT_145ada8f8.vtable = &DAT_142d7def0;
    DAT_145ada900.vtable = &DAT_142d7df10;
    DAT_145ada908.vtable = &DAT_142d7df30;
    FUN_142936bcc(FUN_142bedb40);
}
}   // namespace f4m_142ac0c60

// @f4 0x142ac0d00
namespace f4m_142ac0d00 {
struct StaticSlot {
    void* vtable;
};

int FUN_141102890();
void FUN_141208540(StaticSlot* slot, int value);
void FUN_141208300(StaticSlot* slot, int value);
void FUN_141205100(StaticSlot* slot);
int FUN_142936bcc(void (*callback)());
void FUN_142bedb80();

extern StaticSlot DAT_145ada8b0;
extern StaticSlot DAT_145ada8b8;
extern StaticSlot DAT_145ada8c0;
extern StaticSlot DAT_145ada8c8;
extern StaticSlot DAT_145ada8d0;
extern StaticSlot DAT_145ada8d8;
extern char DAT_142d7dac8;
extern char DAT_142d7dae8;
extern char DAT_142d7db00;
extern char DAT_142d7db20;
extern char DAT_142d7db40;
extern char DAT_142d7db60;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void FUN_142ac0d00() {
    FUN_141208540(&DAT_145ada8b0, FUN_141102890());
    FUN_141208300(&DAT_145ada8b8, FUN_141102890());
    FUN_141205100(&DAT_145ada8c0);
    DAT_145ada8b0.vtable = &DAT_142d7dac8;
    DAT_145ada8b8.vtable = &DAT_142d7dae8;
    DAT_145ada8c0.vtable = &DAT_142d7db00;
    DAT_145ada8c8.vtable = &DAT_142d7db20;
    DAT_145ada8d0.vtable = &DAT_142d7db40;
    DAT_145ada8d8.vtable = &DAT_142d7db60;
    FUN_142936bcc(FUN_142bedb80);
}
}   // namespace f4m_142ac0d00

// @f4 0x142ac0e00
namespace f4m_142ac0e00 {
extern float DAT_1437f1038;
extern float DAT_145ada684;

float FUN_142ac0e00()
{
    DAT_145ada684 = 1.0f / DAT_1437f1038;
    return 1.0f / DAT_1437f1038;
}
}   // namespace f4m_142ac0e00

// @f4 0x142ac0e20
namespace f4m_142ac0e20 {
extern float DAT_145ada67c;
extern float DAT_145ada680;

void FUN_142ac0e20()
{
    DAT_145ada680 = DAT_145ada67c;
}
}   // namespace f4m_142ac0e20

// @f4 0x142ac0e40
namespace f4m_142ac0e40 {
extern float DAT_145ada670;
extern float DAT_145ada674;

void FUN_142ac0e40()
{
    DAT_145ada674 = DAT_145ada670;
}
}   // namespace f4m_142ac0e40

// @f4 0x142ac0e60
namespace f4m_142ac0e60 {
extern float DAT_145ada670;
extern float DAT_145ada678;

void FUN_142ac0e60()
{
    DAT_145ada678 = DAT_145ada670;
}
}   // namespace f4m_142ac0e60

// @f4 0x142ac0e80
namespace f4m_142ac0e80 {
extern unsigned char DAT_145ada890[];
void FUN_141204490(void*);
void FUN_142936bcc(void (*)());
void FUN_142bedc00();

void FUN_142ac0e80()
{
    FUN_141204490(DAT_145ada890);
    FUN_142936bcc(FUN_142bedc00);
}
}   // namespace f4m_142ac0e80

// @f4 0x142ac0ea0
namespace f4m_142ac0ea0 {
extern unsigned char DAT_145ada898[];
void FUN_141204580(void*);
void FUN_142936bcc(void (*)());
void FUN_142bedc10();

void FUN_142ac0ea0()
{
    FUN_141204580(DAT_145ada898);
    FUN_142936bcc(FUN_142bedc10);
}
}   // namespace f4m_142ac0ea0

// @f4 0x142ac0ec0
namespace f4m_142ac0ec0 {
struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada7f0;
extern StaticObject DAT_145ada7f8;
extern StaticObject DAT_145ada800;
extern StaticObject DAT_145ada808;
extern char DAT_142d7cb30;
extern char DAT_142d7cb50;
extern char DAT_142d7cb70;
extern char DAT_142d7cb90;

void DAT_142bedc20();

void FUN_141203890(StaticObject* object);
void FUN_141202b10(StaticObject* object);
void FUN_141201d90(StaticObject* object);
void FUN_141201010(StaticObject* object);
int FUN_142936bcc(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int FUN_142ac0ec0()
{
    FUN_141203890(&DAT_145ada7f0);
    FUN_141202b10(&DAT_145ada7f8);
    FUN_141201d90(&DAT_145ada800);
    FUN_141201010(&DAT_145ada808);
    DAT_145ada7f0.vtable = &DAT_142d7cb30;
    DAT_145ada7f8.vtable = &DAT_142d7cb50;
    DAT_145ada800.vtable = &DAT_142d7cb70;
    DAT_145ada808.vtable = &DAT_142d7cb90;
    return FUN_142936bcc(DAT_142bedc20);
}
}   // namespace f4m_142ac0ec0

// @f4 0x142ac0f40
namespace f4m_142ac0f40 {
struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada7b0;
extern StaticObject DAT_145ada7b8;
extern StaticObject DAT_145ada7c0;
extern StaticObject DAT_145ada7c8;
extern char DAT_142d7c630;
extern char DAT_142d7c650;
extern char DAT_142d7c670;
extern char DAT_142d7c690;

void DAT_142bedc50();

void FUN_141203950(StaticObject* object);
void FUN_141202bd0(StaticObject* object);
void FUN_141201e50(StaticObject* object);
void FUN_1412010d0(StaticObject* object);
int FUN_142936bcc(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int FUN_142ac0f40()
{
    FUN_141203950(&DAT_145ada7b0);
    FUN_141202bd0(&DAT_145ada7b8);
    FUN_141201e50(&DAT_145ada7c0);
    FUN_1412010d0(&DAT_145ada7c8);
    DAT_145ada7b0.vtable = &DAT_142d7c630;
    DAT_145ada7b8.vtable = &DAT_142d7c650;
    DAT_145ada7c0.vtable = &DAT_142d7c670;
    DAT_145ada7c8.vtable = &DAT_142d7c690;
    return FUN_142936bcc(DAT_142bedc50);
}
}   // namespace f4m_142ac0f40

// @f4 0x142ac0fc0
namespace f4m_142ac0fc0 {
struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada7d0;
extern StaticObject DAT_145ada7d8;
extern StaticObject DAT_145ada7e0;
extern StaticObject DAT_145ada7e8;
extern char DAT_142d7c8b0;
extern char DAT_142d7c8d0;
extern char DAT_142d7c8f0;
extern char DAT_142d7c910;

void DAT_142bedc80();

void FUN_141203a10(StaticObject* object);
void FUN_141202c90(StaticObject* object);
void FUN_141201f10(StaticObject* object);
void FUN_141201190(StaticObject* object);
int FUN_142936bcc(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int FUN_142ac0fc0()
{
    FUN_141203a10(&DAT_145ada7d0);
    FUN_141202c90(&DAT_145ada7d8);
    FUN_141201f10(&DAT_145ada7e0);
    FUN_141201190(&DAT_145ada7e8);
    DAT_145ada7d0.vtable = &DAT_142d7c8b0;
    DAT_145ada7d8.vtable = &DAT_142d7c8d0;
    DAT_145ada7e0.vtable = &DAT_142d7c8f0;
    DAT_145ada7e8.vtable = &DAT_142d7c910;
    return FUN_142936bcc(DAT_142bedc80);
}
}   // namespace f4m_142ac0fc0

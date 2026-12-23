// src/f4staging/f4blk_142ab0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142abd000
namespace f4m_142abd000 {
extern float DAT_145ad8fc8;
extern float DAT_145ad8fe4;

// Derives one global setting from another at startup.
void FUN_142abd000()
{
    DAT_145ad8fe4 = DAT_145ad8fc8 * 60.0f;
}
}   // namespace f4m_142abd000

// @f4 0x142abd020
namespace f4m_142abd020 {
extern unsigned char DAT_145ad8fc0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abd020()
{
	FUN_1414a5bf0(DAT_145ad8fc0, 0);
}
}   // namespace f4m_142abd020

// @f4 0x142abd030
namespace f4m_142abd030 {
extern float DAT_1437d1b30;
extern float DAT_145ad8fdc;

// Derives one global setting from another at startup.
void FUN_142abd030()
{
    DAT_145ad8fdc = 1.0f / DAT_1437d1b30;
}
}   // namespace f4m_142abd030

// @f4 0x142abd050
namespace f4m_142abd050 {
extern float DAT_145ad8fd4;
extern float DAT_145ad8fd8;

void FUN_142abd050()
{
    DAT_145ad8fd8 = DAT_145ad8fd4;
}
}   // namespace f4m_142abd050

// @f4 0x142abd070
namespace f4m_142abd070 {
extern float DAT_145ad8fc8;
extern float DAT_145ad8fcc;

void FUN_142abd070()
{
    DAT_145ad8fcc = DAT_145ad8fc8;
}
}   // namespace f4m_142abd070

// @f4 0x142abd090
namespace f4m_142abd090 {
extern float DAT_145ad8fc8;
extern float DAT_145ad8fd0;

void FUN_142abd090()
{
    DAT_145ad8fd0 = DAT_145ad8fc8;
}
}   // namespace f4m_142abd090

// @f4 0x142abd0b0
namespace f4m_142abd0b0 {
extern float DAT_145ad8fdc;
extern float DAT_145ad9010;
extern float DAT_145ad9014;
extern float DAT_145ad9018;

void FUN_142abd0b0()
{
	DAT_145ad9010 = DAT_145ad8fdc;
	DAT_145ad9014 = DAT_145ad8fdc;
	DAT_145ad9018 = DAT_145ad8fdc;
}
}   // namespace f4m_142abd0b0

// @f4 0x142abd0e0
namespace f4m_142abd0e0 {
extern float DAT_1437d1b30;
extern float DAT_145ad9000;
extern float DAT_145ad9004;
extern float DAT_145ad9008;

void FUN_142abd0e0()
{
	DAT_145ad9000 = DAT_1437d1b30;
	DAT_145ad9004 = DAT_1437d1b30;
	DAT_145ad9008 = DAT_1437d1b30;
}
}   // namespace f4m_142abd0e0

// @f4 0x142abd110
namespace f4m_142abd110 {
extern unsigned char DAT_1438cd038[];
void FUN_142bebf60();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abd110() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bebf60);
}
}   // namespace f4m_142abd110

// @f4 0x142abd140
namespace f4m_142abd140 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abd140()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abd140

// @f4 0x142abd150
namespace f4m_142abd150 {
void FUN_142936bcc(void (*)());
void FUN_142bebfc0();

void FUN_142abd150()
{
    FUN_142936bcc(FUN_142bebfc0);
}
}   // namespace f4m_142abd150

// @f4 0x142abd160
namespace f4m_142abd160 {
void FUN_142936bcc(void (*)());
void FUN_142bebfd0();

void FUN_142abd160()
{
    FUN_142936bcc(FUN_142bebfd0);
}
}   // namespace f4m_142abd160

// @f4 0x142abd170
namespace f4m_142abd170 {
void FUN_142936bcc(void (*)());
void FUN_142bebfe0();

void FUN_142abd170()
{
    FUN_142936bcc(FUN_142bebfe0);
}
}   // namespace f4m_142abd170

// @f4 0x142abd180
namespace f4m_142abd180 {
void FUN_142936bcc(void (*)());
void FUN_142bebff0();

void FUN_142abd180()
{
    FUN_142936bcc(FUN_142bebff0);
}
}   // namespace f4m_142abd180

// @f4 0x142abd190
namespace f4m_142abd190 {
extern float DAT_145ad90b8;
extern float DAT_145ad90c4;

// Derives one global setting from another at startup.
void FUN_142abd190()
{
    DAT_145ad90c4 = DAT_145ad90b8 * 15.0f;
}
}   // namespace f4m_142abd190

// @f4 0x142abd1b0
namespace f4m_142abd1b0 {
extern float DAT_1437d27e8;
extern float DAT_145ad90b8;

void FUN_142abd1b0()
{
    DAT_145ad90b8 = DAT_1437d27e8;
}
}   // namespace f4m_142abd1b0

// @f4 0x142abd1d0
namespace f4m_142abd1d0 {
extern unsigned char DAT_145ad90b0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abd1d0()
{
	FUN_1414a5bf0(DAT_145ad90b0, 0);
}
}   // namespace f4m_142abd1d0

// @f4 0x142abd1e0
namespace f4m_142abd1e0 {
extern float DAT_1437d281c;
extern float DAT_145ad90cc;

// Derives one global setting from another at startup.
void FUN_142abd1e0()
{
    DAT_145ad90cc = 1.0f / DAT_1437d281c;
}
}   // namespace f4m_142abd1e0

// @f4 0x142abd200
namespace f4m_142abd200 {
extern float DAT_145ad90c4;
extern float DAT_145ad90c8;

void FUN_142abd200()
{
    DAT_145ad90c8 = DAT_145ad90c4;
}
}   // namespace f4m_142abd200

// @f4 0x142abd220
namespace f4m_142abd220 {
extern float DAT_145ad90c4;
extern float DAT_145ad90d0;

void FUN_142abd220()
{
    DAT_145ad90d0 = DAT_145ad90c4;
}
}   // namespace f4m_142abd220

// @f4 0x142abd240
namespace f4m_142abd240 {
extern float DAT_145ad90b8;
extern float DAT_145ad90bc;

void FUN_142abd240()
{
    DAT_145ad90bc = DAT_145ad90b8;
}
}   // namespace f4m_142abd240

// @f4 0x142abd260
namespace f4m_142abd260 {
extern float DAT_145ad90b8;
extern float DAT_145ad90c0;

void FUN_142abd260()
{
    DAT_145ad90c0 = DAT_145ad90b8;
}
}   // namespace f4m_142abd260

// @f4 0x142abd280
namespace f4m_142abd280 {
extern float DAT_145ad90cc;
extern float DAT_145ad90f0;
extern float DAT_145ad90f4;
extern float DAT_145ad90f8;

void FUN_142abd280()
{
	DAT_145ad90f0 = DAT_145ad90cc;
	DAT_145ad90f4 = DAT_145ad90cc;
	DAT_145ad90f8 = DAT_145ad90cc;
}
}   // namespace f4m_142abd280

// @f4 0x142abd2b0
namespace f4m_142abd2b0 {
extern float DAT_1437d281c;
extern float DAT_145ad90e0;
extern float DAT_145ad90e4;
extern float DAT_145ad90e8;

void FUN_142abd2b0()
{
	DAT_145ad90e0 = DAT_1437d281c;
	DAT_145ad90e4 = DAT_1437d281c;
	DAT_145ad90e8 = DAT_1437d281c;
}
}   // namespace f4m_142abd2b0

// @f4 0x142abd2e0
namespace f4m_142abd2e0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bec000();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abd2e0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bec000);
}
}   // namespace f4m_142abd2e0

// @f4 0x142abd310
namespace f4m_142abd310 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abd310()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abd310

// @f4 0x142abd320
namespace f4m_142abd320 {
void FUN_142936bcc(void (*)());
void FUN_142bec060();

void FUN_142abd320()
{
    FUN_142936bcc(FUN_142bec060);
}
}   // namespace f4m_142abd320

// @f4 0x142abd330
namespace f4m_142abd330 {
void FUN_142936bcc(void (*)());
void FUN_142bec070();

void FUN_142abd330()
{
    FUN_142936bcc(FUN_142bec070);
}
}   // namespace f4m_142abd330

// @f4 0x142abd340
namespace f4m_142abd340 {
void FUN_142936bcc(void (*)());
void FUN_142bec080();

void FUN_142abd340()
{
    FUN_142936bcc(FUN_142bec080);
}
}   // namespace f4m_142abd340

// @f4 0x142abd350
namespace f4m_142abd350 {
extern float DAT_145ad9108;
extern float DAT_145ad9114;

// Derives one global setting from another at startup.
void FUN_142abd350()
{
    DAT_145ad9114 = DAT_145ad9108 * 15.0f;
}
}   // namespace f4m_142abd350

// @f4 0x142abd370
namespace f4m_142abd370 {
extern float DAT_1437d2828;
extern float DAT_145ad9108;

void FUN_142abd370()
{
    DAT_145ad9108 = DAT_1437d2828;
}
}   // namespace f4m_142abd370

// @f4 0x142abd390
namespace f4m_142abd390 {
extern float DAT_145ad9108;
extern float DAT_145ad9148;

// Derives one global setting from another at startup.
void FUN_142abd390()
{
    DAT_145ad9148 = DAT_145ad9108 * 60.0f;
}
}   // namespace f4m_142abd390

// @f4 0x142abd3b0
namespace f4m_142abd3b0 {
extern unsigned char DAT_145ad9100[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abd3b0()
{
	FUN_1414a5bf0(DAT_145ad9100, 0);
}
}   // namespace f4m_142abd3b0

// @f4 0x142abd3c0
namespace f4m_142abd3c0 {
class AITimeStamp;

// Named key into a combat blackboard holding a value of type T.
template <class T>
class CombatBlackboardKey {
public:
    virtual ~CombatBlackboardKey();

    const char* name;
};

class CombatBlackboardKeyRegistry;

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // per-thread allocation context
extern uint8_t DAT_145ad9120[];                     // the FindAttackLocationFailedTimeStamp key
void FUN_141001360(void* key, const char* name);    // initializes the key's name
CombatBlackboardKeyRegistry* FUN_14088d9d0();       // returns the key registry
void FUN_141001b70(CombatBlackboardKeyRegistry* registry, void* key);
void FUN_142bec090();                               // destroys the key at exit
int FUN_142936bcc(void (*func)());

// src: STRING "FindAttackLocationFailedTimeStamp" (dynamic initializer of the combat blackboard key)
int InitFindAttackLocationFailedTimeStampKey()
{
    FUN_141001360(DAT_145ad9120, "FindAttackLocationFailedTimeStamp");
    new (DAT_145ad9120) CombatBlackboardKey<AITimeStamp>;
    uint32_t savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    FUN_141001b70(FUN_14088d9d0(), DAT_145ad9120);
    DAT_146a8c9c0 = savedContext;
    return FUN_142936bcc(FUN_142bec090);
}
}   // namespace f4m_142abd3c0

// @f4 0x142abd440
namespace f4m_142abd440 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFindAttackLocation {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeFindAttackLocation DAT_145ad9130;
// vtable of CombatBehaviorTreeFindAttackLocation (src: RTTI)
extern const void* const DAT_142d6a8b8[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142bec0a0();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "FindAttackLocation": dynamic initializer of the global CombatBehaviorTreeFindAttackLocation
void InitCombatBehaviorTreeFindAttackLocation()
{
    FUN_1410c9500(&DAT_145ad9130, "FindAttackLocation");
    DAT_145ad9130.vtable = DAT_142d6a8b8;
    FUN_142936bcc(DAT_142bec0a0);
}
}   // namespace f4m_142abd440

// @f4 0x142abd480
namespace f4m_142abd480 {

struct StaticSlot {
    void* vtable;
};

int FUN_141112a60();
void FUN_14110c9e0(StaticSlot* slot, int value);
void FUN_14110c920(StaticSlot* slot, int value);
void FUN_14110c580(StaticSlot* slot);
int FUN_142936bcc(void (*callback)());
void FUN_142bec0b0();

extern StaticSlot DAT_145ad9150;
extern StaticSlot DAT_145ad9158;
extern StaticSlot DAT_145ad9160;
extern StaticSlot DAT_145ad9168;
extern StaticSlot DAT_145ad9170;
extern StaticSlot DAT_145ad9178;
extern char DAT_142d6acc8;
extern char DAT_142d6ace8;
extern char DAT_142d6ad00;
extern char DAT_142d6ad20;
extern char DAT_142d6ad40;
extern char DAT_142d6ad60;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void FUN_142abd480() {
    FUN_14110c9e0(&DAT_145ad9150, FUN_141112a60());
    FUN_14110c920(&DAT_145ad9158, FUN_141112a60());
    FUN_14110c580(&DAT_145ad9160);
    DAT_145ad9150.vtable = &DAT_142d6acc8;
    DAT_145ad9158.vtable = &DAT_142d6ace8;
    DAT_145ad9160.vtable = &DAT_142d6ad00;
    DAT_145ad9168.vtable = &DAT_142d6ad20;
    DAT_145ad9170.vtable = &DAT_142d6ad40;
    DAT_145ad9178.vtable = &DAT_142d6ad60;
    FUN_142936bcc(FUN_142bec0b0);
}
}   // namespace f4m_142abd480

// @f4 0x142abd520
namespace f4m_142abd520 {
extern float DAT_1437d285c;
extern float DAT_145ad911c;

// Derives one global setting from another at startup.
void FUN_142abd520()
{
    DAT_145ad911c = 1.0f / DAT_1437d285c;
}
}   // namespace f4m_142abd520

// @f4 0x142abd540
namespace f4m_142abd540 {
extern float DAT_145ad9114;
extern float DAT_145ad9118;

void FUN_142abd540()
{
    DAT_145ad9118 = DAT_145ad9114;
}
}   // namespace f4m_142abd540

// @f4 0x142abd560
namespace f4m_142abd560 {
extern float DAT_145ad9108;
extern float DAT_145ad910c;

void FUN_142abd560()
{
    DAT_145ad910c = DAT_145ad9108;
}
}   // namespace f4m_142abd560

// @f4 0x142abd580
namespace f4m_142abd580 {
extern float DAT_145ad9108;
extern float DAT_145ad9110;

void FUN_142abd580()
{
    DAT_145ad9110 = DAT_145ad9108;
}
}   // namespace f4m_142abd580

// @f4 0x142abd5a0
namespace f4m_142abd5a0 {
extern float DAT_145ad911c;
extern float DAT_145ad9190;
extern float DAT_145ad9194;
extern float DAT_145ad9198;

void FUN_142abd5a0()
{
	DAT_145ad9190 = DAT_145ad911c;
	DAT_145ad9194 = DAT_145ad911c;
	DAT_145ad9198 = DAT_145ad911c;
}
}   // namespace f4m_142abd5a0

// @f4 0x142abd5d0
namespace f4m_142abd5d0 {
extern float DAT_1437d285c;
extern float DAT_145ad9180;
extern float DAT_145ad9184;
extern float DAT_145ad9188;

void FUN_142abd5d0()
{
	DAT_145ad9180 = DAT_1437d285c;
	DAT_145ad9184 = DAT_1437d285c;
	DAT_145ad9188 = DAT_1437d285c;
}
}   // namespace f4m_142abd5d0

// @f4 0x142abd600
namespace f4m_142abd600 {
extern unsigned char DAT_1438cd038[];
void FUN_142bec1a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abd600() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bec1a0);
}
}   // namespace f4m_142abd600

// @f4 0x142abd630
namespace f4m_142abd630 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abd630()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abd630

// @f4 0x142abd640
namespace f4m_142abd640 {
void FUN_142bec200();
int FUN_142936bcc(void (*function)());

// Registers the exit-time cleanup routine.
void FUN_142abd640()
{
    FUN_142936bcc(FUN_142bec200);
}
}   // namespace f4m_142abd640

// @f4 0x142abd650
namespace f4m_142abd650 {
void FUN_142936bcc(void (*)());
void FUN_142bec210();

void FUN_142abd650()
{
    FUN_142936bcc(FUN_142bec210);
}
}   // namespace f4m_142abd650

// @f4 0x142abd660
namespace f4m_142abd660 {
void FUN_142936bcc(void (*)());
void FUN_142bec220();

void FUN_142abd660()
{
    FUN_142936bcc(FUN_142bec220);
}
}   // namespace f4m_142abd660

// @f4 0x142abd670
namespace f4m_142abd670 {
extern float DAT_145ad9258;
extern float DAT_145ad9264;

// Derives one global setting from another at startup.
void FUN_142abd670()
{
    DAT_145ad9264 = DAT_145ad9258 * 15.0f;
}
}   // namespace f4m_142abd670

// @f4 0x142abd690
namespace f4m_142abd690 {
extern float DAT_145ad9258;
extern float DAT_145ad9298;

// Derives one global setting from another at startup.
void FUN_142abd690()
{
    DAT_145ad9298 = DAT_145ad9258 * 180.0f;
}
}   // namespace f4m_142abd690

// @f4 0x142abd6b0
namespace f4m_142abd6b0 {
extern float DAT_1437d4cac;
extern float DAT_145ad9258;

void FUN_142abd6b0()
{
    DAT_145ad9258 = DAT_1437d4cac;
}
}   // namespace f4m_142abd6b0

// @f4 0x142abd6d0
namespace f4m_142abd6d0 {
extern float DAT_145ad9258;
extern float DAT_145ad9270;

// Derives one global setting from another at startup.
void FUN_142abd6d0()
{
    DAT_145ad9270 = DAT_145ad9258 * 360.0f;
}
}   // namespace f4m_142abd6d0

// @f4 0x142abd6f0
namespace f4m_142abd6f0 {
extern float DAT_145ad9258;
extern float DAT_145ad929c;

// Derives one global setting from another at startup.
void FUN_142abd6f0()
{
    DAT_145ad929c = DAT_145ad9258 * 45.0f;
}
}   // namespace f4m_142abd6f0

// @f4 0x142abd710
namespace f4m_142abd710 {
extern float DAT_145ad9258;
extern float DAT_145ad9274;

// Derives one global setting from another at startup.
void FUN_142abd710()
{
    DAT_145ad9274 = DAT_145ad9258 * 60.0f;
}
}   // namespace f4m_142abd710

// @f4 0x142abd730
namespace f4m_142abd730 {
extern float DAT_145ad9258;
extern float DAT_145ad92a0;

// Derives one global setting from another at startup.
void FUN_142abd730()
{
    DAT_145ad92a0 = DAT_145ad9258 * 90.0f;
}
}   // namespace f4m_142abd730

// @f4 0x142abd750
namespace f4m_142abd750 {
extern unsigned char DAT_145ad9250[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abd750()
{
	FUN_1414a5bf0(DAT_145ad9250, 0);
}
}   // namespace f4m_142abd750

// @f4 0x142abd760
namespace f4m_142abd760 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFlankingMovement {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeFlankingMovement DAT_145ad9278;
// vtable of CombatBehaviorTreeFlankingMovement (src: RTTI)
extern const void* const DAT_142d6b910[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142bec230();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "FlankingMovement": dynamic initializer of the global CombatBehaviorTreeFlankingMovement
void InitCombatBehaviorTreeFlankingMovement()
{
    FUN_1410c9500(&DAT_145ad9278, "FlankingMovement");
    DAT_145ad9278.vtable = DAT_142d6b910;
    FUN_142936bcc(DAT_142bec230);
}
}   // namespace f4m_142abd760

// @f4 0x142abd7a0
namespace f4m_142abd7a0 {

struct StaticSlot {
    void* vtable;
};

int FUN_14112fae0();
void FUN_141121750(StaticSlot* slot, int value);
void FUN_141121510(StaticSlot* slot, int value);
void FUN_141120990(StaticSlot* slot);
int FUN_142936bcc(void (*callback)());
void FUN_142bec240();

extern StaticSlot DAT_145ad9308;
extern StaticSlot DAT_145ad9310;
extern StaticSlot DAT_145ad9318;
extern StaticSlot DAT_145ad9320;
extern StaticSlot DAT_145ad9328;
extern StaticSlot DAT_145ad9330;
extern char DAT_142d6c5e8;
extern char DAT_142d6c608;
extern char DAT_142d6c620;
extern char DAT_142d6c640;
extern char DAT_142d6c660;
extern char DAT_142d6c680;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void FUN_142abd7a0() {
    FUN_141121750(&DAT_145ad9308, FUN_14112fae0());
    FUN_141121510(&DAT_145ad9310, FUN_14112fae0());
    FUN_141120990(&DAT_145ad9318);
    DAT_145ad9308.vtable = &DAT_142d6c5e8;
    DAT_145ad9310.vtable = &DAT_142d6c608;
    DAT_145ad9318.vtable = &DAT_142d6c620;
    DAT_145ad9320.vtable = &DAT_142d6c640;
    DAT_145ad9328.vtable = &DAT_142d6c660;
    DAT_145ad9330.vtable = &DAT_142d6c680;
    FUN_142936bcc(FUN_142bec240);
}
}   // namespace f4m_142abd7a0

// @f4 0x142abd840
namespace f4m_142abd840 {
// Registers the combat-pathing request specialization whose goal/selection/destination
// policies are all the flanking variants.  src: RTTI 0x1437d4f40

extern "C" {
extern void* DAT_145ad92a8;
extern void* DAT_145ad92b0;
extern void* DAT_145ad92b8;
extern void* DAT_145ad92c0;
extern void* DAT_145ad92c8;
extern void* DAT_145ad92d0;
extern char DAT_142d6bdd8[];
extern char DAT_142d6bdf8[];
extern char DAT_142d6be10[];
extern char DAT_142d6be30[];
extern char DAT_142d6be50[];
extern char DAT_142d6be70[];
extern char DAT_142bec280[];

unsigned int FUN_14112fbf0();
void FUN_141121810(void* slot, unsigned int id);
void FUN_1411215d0(void* slot, unsigned int id);
void FUN_141120a10(void* slot);
void FUN_142936bcc(void* instance);
}

void FUN_142abd840()
{
    unsigned int firstId = FUN_14112fbf0();
    FUN_141121810(&DAT_145ad92a8, firstId);
    unsigned int secondId = FUN_14112fbf0();
    FUN_1411215d0(&DAT_145ad92b0, secondId);
    FUN_141120a10(&DAT_145ad92b8);

    DAT_145ad92a8 = DAT_142d6bdd8;
    DAT_145ad92b0 = DAT_142d6bdf8;
    DAT_145ad92b8 = DAT_142d6be10;
    DAT_145ad92c0 = DAT_142d6be30;
    DAT_145ad92c8 = DAT_142d6be50;
    DAT_145ad92d0 = DAT_142d6be70;

    FUN_142936bcc(&DAT_142bec280);
}
}   // namespace f4m_142abd840

// @f4 0x142abd8e0
namespace f4m_142abd8e0 {

struct StaticSlot {
    void* vtable;
};

int FUN_14112fd00();
void FUN_1411218d0(StaticSlot* slot, int value);
void FUN_141121690(StaticSlot* slot, int value);
void FUN_141120a90(StaticSlot* slot);
int FUN_142936bcc(void (*callback)());
void FUN_142bec2c0();

extern StaticSlot DAT_145ad92d8;
extern StaticSlot DAT_145ad92e0;
extern StaticSlot DAT_145ad92e8;
extern StaticSlot DAT_145ad92f0;
extern StaticSlot DAT_145ad92f8;
extern StaticSlot DAT_145ad9300;
extern char DAT_142d6c1d0;
extern char DAT_142d6c1f0;
extern char DAT_142d6c208;
extern char DAT_142d6c228;
extern char DAT_142d6c248;
extern char DAT_142d6c268;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void FUN_142abd8e0() {
    FUN_1411218d0(&DAT_145ad92d8, FUN_14112fd00());
    FUN_141121690(&DAT_145ad92e0, FUN_14112fd00());
    FUN_141120a90(&DAT_145ad92e8);
    DAT_145ad92d8.vtable = &DAT_142d6c1d0;
    DAT_145ad92e0.vtable = &DAT_142d6c1f0;
    DAT_145ad92e8.vtable = &DAT_142d6c208;
    DAT_145ad92f0.vtable = &DAT_142d6c228;
    DAT_145ad92f8.vtable = &DAT_142d6c248;
    DAT_145ad9300.vtable = &DAT_142d6c268;
    FUN_142936bcc(FUN_142bec2c0);
}
}   // namespace f4m_142abd8e0

// @f4 0x142abd980
namespace f4m_142abd980 {
extern float DAT_1437d4ce0;
extern float DAT_145ad926c;

// Derives one global setting from another at startup.
void FUN_142abd980()
{
    DAT_145ad926c = 1.0f / DAT_1437d4ce0;
}
}   // namespace f4m_142abd980

// @f4 0x142abd9a0
namespace f4m_142abd9a0 {
extern float DAT_145ad9264;
extern float DAT_145ad9268;

void FUN_142abd9a0()
{
    DAT_145ad9268 = DAT_145ad9264;
}
}   // namespace f4m_142abd9a0

// @f4 0x142abd9c0
namespace f4m_142abd9c0 {
extern float DAT_145ad9258;
extern float DAT_145ad925c;

void FUN_142abd9c0()
{
    DAT_145ad925c = DAT_145ad9258;
}
}   // namespace f4m_142abd9c0

// @f4 0x142abd9e0
namespace f4m_142abd9e0 {
extern float DAT_145ad9258;
extern float DAT_145ad9260;

void FUN_142abd9e0()
{
    DAT_145ad9260 = DAT_145ad9258;
}
}   // namespace f4m_142abd9e0

// @f4 0x142abda00
namespace f4m_142abda00 {
struct GlobalObject;
extern GlobalObject DAT_145ad9290;
void FUN_1411206f0(GlobalObject* object);
void FUN_142bec360();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142abda00()
{
    FUN_1411206f0(&DAT_145ad9290);
    return FUN_142936bcc(FUN_142bec360);
}
}   // namespace f4m_142abda00

// @f4 0x142abda20
namespace f4m_142abda20 {
extern float DAT_145ad926c;
extern float DAT_145ad9350;
extern float DAT_145ad9354;
extern float DAT_145ad9358;

void FUN_142abda20()
{
	DAT_145ad9350 = DAT_145ad926c;
	DAT_145ad9354 = DAT_145ad926c;
	DAT_145ad9358 = DAT_145ad926c;
}
}   // namespace f4m_142abda20

// @f4 0x142abda50
namespace f4m_142abda50 {
extern float DAT_1437d4ce0;
extern float DAT_145ad9340;
extern float DAT_145ad9344;
extern float DAT_145ad9348;

void FUN_142abda50()
{
	DAT_145ad9340 = DAT_1437d4ce0;
	DAT_145ad9344 = DAT_1437d4ce0;
	DAT_145ad9348 = DAT_1437d4ce0;
}
}   // namespace f4m_142abda50

// @f4 0x142abda80
namespace f4m_142abda80 {
extern unsigned char DAT_1438cd038[];
void FUN_142bec3e0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abda80() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bec3e0);
}
}   // namespace f4m_142abda80

// @f4 0x142abdab0
namespace f4m_142abdab0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abdab0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abdab0

// @f4 0x142abdac0
namespace f4m_142abdac0 {
void FUN_142936bcc(void (*)());
void FUN_142bec440();

void FUN_142abdac0()
{
    FUN_142936bcc(FUN_142bec440);
}
}   // namespace f4m_142abdac0

// @f4 0x142abdad0
namespace f4m_142abdad0 {
void FUN_142936bcc(void (*)());
void FUN_142bec450();

void FUN_142abdad0()
{
    FUN_142936bcc(FUN_142bec450);
}
}   // namespace f4m_142abdad0

// @f4 0x142abdae0
namespace f4m_142abdae0 {
void FUN_142936bcc(void (*)());
void FUN_142bec460();

void FUN_142abdae0()
{
    FUN_142936bcc(FUN_142bec460);
}
}   // namespace f4m_142abdae0

// @f4 0x142abdaf0
namespace f4m_142abdaf0 {
extern float DAT_145ad94c8;
extern float DAT_145ad94d4;

// Derives one global setting from another at startup.
void FUN_142abdaf0()
{
    DAT_145ad94d4 = DAT_145ad94c8 * 15.0f;
}
}   // namespace f4m_142abdaf0

// @f4 0x142abdb10
namespace f4m_142abdb10 {
extern float DAT_145ad94c8;
extern float DAT_145ad9500;

// Derives one global setting from another at startup.
void FUN_142abdb10()
{
    DAT_145ad9500 = DAT_145ad94c8 * 180.0f;
}
}   // namespace f4m_142abdb10

// @f4 0x142abdb30
namespace f4m_142abdb30 {
extern float DAT_1437dae54;
extern float DAT_145ad94c8;

void FUN_142abdb30()
{
    DAT_145ad94c8 = DAT_1437dae54;
}
}   // namespace f4m_142abdb30

// @f4 0x142abdb50
namespace f4m_142abdb50 {
extern unsigned char DAT_145ad94c0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abdb50()
{
	FUN_1414a5bf0(DAT_145ad94c0, 0);
}
}   // namespace f4m_142abdb50

// @f4 0x142abdb60
namespace f4m_142abdb60 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFlee {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeFlee DAT_145ad9508;
// vtable of CombatBehaviorTreeFlee (src: RTTI)
extern const void* const DAT_142d6e098[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142bec470();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "Flee": dynamic initializer of the global CombatBehaviorTreeFlee
void InitCombatBehaviorTreeFlee()
{
    FUN_1410c9500(&DAT_145ad9508, "Flee");
    DAT_145ad9508.vtable = DAT_142d6e098;
    FUN_142936bcc(DAT_142bec470);
}
}   // namespace f4m_142abdb60

// @f4 0x142abdba0
namespace f4m_142abdba0 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeHide {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeHide DAT_145ad9550;
// vtable of CombatBehaviorTreeHide (src: RTTI)
extern const void* const DAT_142d6e5b0[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142bec480();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "Hide": dynamic initializer of the global CombatBehaviorTreeHide
void InitCombatBehaviorTreeHide()
{
    FUN_1410c9500(&DAT_145ad9550, "Hide");
    DAT_145ad9550.vtable = DAT_142d6e5b0;
    FUN_142936bcc(DAT_142bec480);
}
}   // namespace f4m_142abdba0

// @f4 0x142abdbe0
namespace f4m_142abdbe0 {
extern unsigned char DAT_145ad94f0[];
void FUN_1410013b0(void*, const char*, int);
void FUN_142936bcc(void (*)());
void FUN_142bec490();

void FUN_142abdbe0()
{
    FUN_1410013b0(DAT_145ad94f0, "Hiding", 1);
    FUN_142936bcc(FUN_142bec490);
}
}   // namespace f4m_142abdbe0

// @f4 0x142abdc10
namespace f4m_142abdc10 {
extern char DAT_142d6e078;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad94e0;
extern char DAT_142d6e038;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bec4a0();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142abdc10() {
    FUN_141001360(&DAT_145ad94e0, &DAT_142d6e078);
    DAT_145ad94e0.vtable = &DAT_142d6e038;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad94e0);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bec4a0);
}
}   // namespace f4m_142abdc10

// @f4 0x142abdc90
namespace f4m_142abdc90 {

struct StaticSlot {
    void* vtable;
};

int FUN_14114a5a0();
void FUN_141142f90(StaticSlot* slot, int value);
void FUN_141142ed0(StaticSlot* slot, int value);
void FUN_141142b30(StaticSlot* slot);
int FUN_142936bcc(void (*callback)());
void FUN_142bec4b0();

extern StaticSlot DAT_145ad9520;
extern StaticSlot DAT_145ad9528;
extern StaticSlot DAT_145ad9530;
extern StaticSlot DAT_145ad9538;
extern StaticSlot DAT_145ad9540;
extern StaticSlot DAT_145ad9548;
extern char DAT_142d6e4f8;
extern char DAT_142d6e518;
extern char DAT_142d6e530;
extern char DAT_142d6e550;
extern char DAT_142d6e570;
extern char DAT_142d6e590;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void FUN_142abdc90() {
    FUN_141142f90(&DAT_145ad9520, FUN_14114a5a0());
    FUN_141142ed0(&DAT_145ad9528, FUN_14114a5a0());
    FUN_141142b30(&DAT_145ad9530);
    DAT_145ad9520.vtable = &DAT_142d6e4f8;
    DAT_145ad9528.vtable = &DAT_142d6e518;
    DAT_145ad9530.vtable = &DAT_142d6e530;
    DAT_145ad9538.vtable = &DAT_142d6e550;
    DAT_145ad9540.vtable = &DAT_142d6e570;
    DAT_145ad9548.vtable = &DAT_142d6e590;
    FUN_142936bcc(FUN_142bec4b0);
}
}   // namespace f4m_142abdc90

// @f4 0x142abdd30
namespace f4m_142abdd30 {
extern float DAT_1437dae88;
extern float DAT_145ad94dc;

// Derives one global setting from another at startup.
void FUN_142abdd30()
{
    DAT_145ad94dc = 1.0f / DAT_1437dae88;
}
}   // namespace f4m_142abdd30

// @f4 0x142abdd50
namespace f4m_142abdd50 {
extern float DAT_145ad94d4;
extern float DAT_145ad94d8;

void FUN_142abdd50()
{
    DAT_145ad94d8 = DAT_145ad94d4;
}
}   // namespace f4m_142abdd50

// @f4 0x142abdd70
namespace f4m_142abdd70 {
extern float DAT_145ad94c8;
extern float DAT_145ad94cc;

void FUN_142abdd70()
{
    DAT_145ad94cc = DAT_145ad94c8;
}
}   // namespace f4m_142abdd70

// @f4 0x142abdd90
namespace f4m_142abdd90 {
extern float DAT_145ad94c8;
extern float DAT_145ad94d0;

void FUN_142abdd90()
{
    DAT_145ad94d0 = DAT_145ad94c8;
}
}   // namespace f4m_142abdd90

// @f4 0x142abddb0
namespace f4m_142abddb0 {
extern float DAT_145ad94dc;
extern float DAT_145ad9580;
extern float DAT_145ad9584;
extern float DAT_145ad9588;

void FUN_142abddb0()
{
	DAT_145ad9580 = DAT_145ad94dc;
	DAT_145ad9584 = DAT_145ad94dc;
	DAT_145ad9588 = DAT_145ad94dc;
}
}   // namespace f4m_142abddb0

// @f4 0x142abdde0
namespace f4m_142abdde0 {
extern float DAT_1437dae88;
extern float DAT_145ad9570;
extern float DAT_145ad9574;
extern float DAT_145ad9578;

void FUN_142abdde0()
{
	DAT_145ad9570 = DAT_1437dae88;
	DAT_145ad9574 = DAT_1437dae88;
	DAT_145ad9578 = DAT_1437dae88;
}
}   // namespace f4m_142abdde0

// @f4 0x142abde10
namespace f4m_142abde10 {
extern unsigned char DAT_1438cd038[];
void FUN_142bec660();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abde10() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bec660);
}
}   // namespace f4m_142abde10

// @f4 0x142abde40
namespace f4m_142abde40 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abde40()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abde40

// @f4 0x142abde50
namespace f4m_142abde50 {
void FUN_142936bcc(void (*)());
void FUN_142bec6c0();

void FUN_142abde50()
{
    FUN_142936bcc(FUN_142bec6c0);
}
}   // namespace f4m_142abde50

// @f4 0x142abde60
namespace f4m_142abde60 {
void FUN_142936bcc(void (*)());
void FUN_142bec6d0();

void FUN_142abde60()
{
    FUN_142936bcc(FUN_142bec6d0);
}
}   // namespace f4m_142abde60

// @f4 0x142abde70
namespace f4m_142abde70 {
void FUN_142936bcc(void (*)());
void FUN_142bec6e0();

void FUN_142abde70()
{
    FUN_142936bcc(FUN_142bec6e0);
}
}   // namespace f4m_142abde70

// @f4 0x142abde80
namespace f4m_142abde80 {
void FUN_142936bcc(void (*)());
void FUN_142bec6f0();

void FUN_142abde80()
{
    FUN_142936bcc(FUN_142bec6f0);
}
}   // namespace f4m_142abde80

// @f4 0x142abde90
namespace f4m_142abde90 {
void FUN_142936bcc(void (*)());
void FUN_142bec700();

void FUN_142abde90()
{
    FUN_142936bcc(FUN_142bec700);
}
}   // namespace f4m_142abde90

// @f4 0x142abdea0
namespace f4m_142abdea0 {
void FUN_142936bcc(void (*)());
void FUN_142bec710();

void FUN_142abdea0()
{
    FUN_142936bcc(FUN_142bec710);
}
}   // namespace f4m_142abdea0

// @f4 0x142abdeb0
namespace f4m_142abdeb0 {
extern float DAT_145ad9718;
extern float DAT_145ad9724;

// Derives one global setting from another at startup.
void FUN_142abdeb0()
{
    DAT_145ad9724 = DAT_145ad9718 * 15.0f;
}
}   // namespace f4m_142abdeb0

// @f4 0x142abded0
namespace f4m_142abded0 {
extern float DAT_1437dda4c;
extern float DAT_145ad9718;

void FUN_142abded0()
{
    DAT_145ad9718 = DAT_1437dda4c;
}
}   // namespace f4m_142abded0

// @f4 0x142abdef0
namespace f4m_142abdef0 {
extern unsigned char DAT_145ad9710[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abdef0()
{
	FUN_1414a5bf0(DAT_145ad9710, 0);
}
}   // namespace f4m_142abdef0

// @f4 0x142abdf00
namespace f4m_142abdf00 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFlight {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeFlight DAT_145ad9738;
// vtable of CombatBehaviorTreeFlight (src: RTTI)
extern const void* const DAT_142d6f970[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142bec720();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "Flight": dynamic initializer of the global CombatBehaviorTreeFlight
void InitCombatBehaviorTreeFlight()
{
    FUN_1410c9500(&DAT_145ad9738, "Flight");
    DAT_145ad9738.vtable = DAT_142d6f970;
    FUN_142936bcc(DAT_142bec720);
}
}   // namespace f4m_142abdf00

// @f4 0x142abdf40
namespace f4m_142abdf40 {
extern float DAT_1437dda80;
extern float DAT_145ad972c;

// Derives one global setting from another at startup.
void FUN_142abdf40()
{
    DAT_145ad972c = 1.0f / DAT_1437dda80;
}
}   // namespace f4m_142abdf40

// @f4 0x142abdf60
namespace f4m_142abdf60 {
extern float DAT_145ad9724;
extern float DAT_145ad9728;

void FUN_142abdf60()
{
    DAT_145ad9728 = DAT_145ad9724;
}
}   // namespace f4m_142abdf60

// @f4 0x142abdf80
namespace f4m_142abdf80 {
extern float DAT_145ad9724;
extern float DAT_145ad9730;

void FUN_142abdf80()
{
    DAT_145ad9730 = DAT_145ad9724;
}
}   // namespace f4m_142abdf80

// @f4 0x142abdfa0
namespace f4m_142abdfa0 {
extern float DAT_145ad9718;
extern float DAT_145ad971c;

void FUN_142abdfa0()
{
    DAT_145ad971c = DAT_145ad9718;
}
}   // namespace f4m_142abdfa0

// @f4 0x142abdfc0
namespace f4m_142abdfc0 {
extern float DAT_145ad9718;
extern float DAT_145ad9720;

void FUN_142abdfc0()
{
    DAT_145ad9720 = DAT_145ad9718;
}
}   // namespace f4m_142abdfc0

// @f4 0x142abdfe0
namespace f4m_142abdfe0 {
struct GlobalObject;
extern GlobalObject DAT_145ad9750;
void FUN_141156c90(GlobalObject* object);
void FUN_142bec730();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142abdfe0()
{
    FUN_141156c90(&DAT_145ad9750);
    return FUN_142936bcc(FUN_142bec730);
}
}   // namespace f4m_142abdfe0

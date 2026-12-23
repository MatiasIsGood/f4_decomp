// src/f4staging/f4blk_142a70000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a71020
namespace f4m_142a71020 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeChargingMovement {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeChargingMovement DAT_145a59428;
// vtable of CombatBehaviorTreeChargingMovement (src: RTTI)
extern const void* const DAT_142d09168[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142bc4dd0();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "ChargingMovement": dynamic initializer of the global CombatBehaviorTreeChargingMovement
void InitCombatBehaviorTreeChargingMovement()
{
    FUN_1410c9500(&DAT_145a59428, "ChargingMovement");
    DAT_145a59428.vtable = DAT_142d09168;
    FUN_142936bcc(DAT_142bc4dd0);
}
}   // namespace f4m_142a71020

// @f4 0x142a71060
namespace f4m_142a71060 {
extern float DAT_145a593f8;
extern float DAT_142c494e8;
extern float DAT_145a59404;

void FUN_142a71060()
{
	DAT_145a59404 = DAT_142c494e8 * DAT_145a593f8;
}
}   // namespace f4m_142a71060

// @f4 0x142a71080
namespace f4m_142a71080 {
extern float DAT_145a593f8;
extern float DAT_142c54434;
extern float DAT_145a59414;

void FUN_142a71080()
{
	DAT_145a59414 = DAT_142c54434 * DAT_145a593f8;
}
}   // namespace f4m_142a71080

// @f4 0x142a710a0
namespace f4m_142a710a0 {
extern float DAT_14374dcfc;
extern float DAT_145a593f8;

void FUN_142a710a0()
{
    DAT_145a593f8 = DAT_14374dcfc;
}
}   // namespace f4m_142a710a0

// @f4 0x142a710c0
namespace f4m_142a710c0 {
extern float DAT_145a593f8;
extern float DAT_142c66a6c;
extern float DAT_145a59410;

void FUN_142a710c0()
{
	DAT_145a59410 = DAT_142c66a6c * DAT_145a593f8;
}
}   // namespace f4m_142a710c0

// @f4 0x142a710e0
namespace f4m_142a710e0 {
extern unsigned char DAT_145a593f0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a710e0()
{
	FUN_1414a5bf0(DAT_145a593f0, 0);
}
}   // namespace f4m_142a710e0

// @f4 0x142a710f0
namespace f4m_142a710f0 {
extern unsigned char DAT_145a59418[];
void FUN_1410013b0(void*, const char*, int);
void FUN_142936bcc(void (*)());
void FUN_142bc4de0();

void FUN_142a710f0()
{
    FUN_1410013b0(DAT_145a59418, "InitialFlourish", 2);
    FUN_142936bcc(FUN_142bc4de0);
}
}   // namespace f4m_142a710f0

// @f4 0x142a71120
namespace f4m_142a71120 {
struct StaticSlot {
    void* vtable;
};

int FUN_140871e00();
void FUN_14085c8c0(StaticSlot* slot, int value);
void FUN_14085c740(StaticSlot* slot, int value);
void FUN_14085bf60(StaticSlot* slot);
int FUN_142936bcc(void (*callback)());
void FUN_142bc4df0();

extern StaticSlot DAT_145a59460;
extern StaticSlot DAT_145a59468;
extern StaticSlot DAT_145a59470;
extern StaticSlot DAT_145a59478;
extern StaticSlot DAT_145a59480;
extern StaticSlot DAT_145a59488;
extern char DAT_142d09ab0;
extern char DAT_142d09ad0;
extern char DAT_142d09ae8;
extern char DAT_142d09b08;
extern char DAT_142d09b28;
extern char DAT_142d09b48;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void FUN_142a71120() {
    FUN_14085c8c0(&DAT_145a59460, FUN_140871e00());
    FUN_14085c740(&DAT_145a59468, FUN_140871e00());
    FUN_14085bf60(&DAT_145a59470);
    DAT_145a59460.vtable = &DAT_142d09ab0;
    DAT_145a59468.vtable = &DAT_142d09ad0;
    DAT_145a59470.vtable = &DAT_142d09ae8;
    DAT_145a59478.vtable = &DAT_142d09b08;
    DAT_145a59480.vtable = &DAT_142d09b28;
    DAT_145a59488.vtable = &DAT_142d09b48;
    FUN_142936bcc(FUN_142bc4df0);
}
}   // namespace f4m_142a71120

// @f4 0x142a711c0
namespace f4m_142a711c0 {
struct RegistrationSlot
{
    const void* dispatch;
};

extern RegistrationSlot DAT_145a59490;
extern RegistrationSlot DAT_145a59498;
extern RegistrationSlot DAT_145a594a0;
extern RegistrationSlot DAT_145a594a8;
extern RegistrationSlot DAT_145a594b0;
extern RegistrationSlot DAT_145a594b8;

extern const void* DAT_142d09ec8[];
extern const void* DAT_142d09ee8[];
extern const void* DAT_142d09f00[];
extern const void* DAT_142d09f20[];
extern const void* DAT_142d09f40[];
extern const void* DAT_142d09f60[];

uint32_t FUN_140871f10();
void FUN_14085c980(RegistrationSlot* slot, uint32_t requestType);
void FUN_14085c800(RegistrationSlot* slot, uint32_t requestType);
void FUN_14085bfe0(RegistrationSlot* slot);
void FUN_142bc4e30();
int FUN_142936bcc(void (*cleanup)());

int FUN_142a711c0()
{
    FUN_14085c980(&DAT_145a59490, FUN_140871f10());
    FUN_14085c800(&DAT_145a59498, FUN_140871f10());
    FUN_14085bfe0(&DAT_145a594a0);
    DAT_145a59490.dispatch = DAT_142d09ec8;
    DAT_145a59498.dispatch = DAT_142d09ee8;
    DAT_145a594a0.dispatch = DAT_142d09f00;
    DAT_145a594a8.dispatch = DAT_142d09f20;
    DAT_145a594b0.dispatch = DAT_142d09f40;
    DAT_145a594b8.dispatch = DAT_142d09f60;
    return FUN_142936bcc(FUN_142bc4e30);
}
}   // namespace f4m_142a711c0

// @f4 0x142a71260
namespace f4m_142a71260 {
extern float DAT_14374dd30;
extern float DAT_145a5940c;

float FUN_142a71260()
{
    DAT_145a5940c = 1.0f / DAT_14374dd30;
    return 1.0f / DAT_14374dd30;
}
}   // namespace f4m_142a71260

// @f4 0x142a71280
namespace f4m_142a71280 {
extern float DAT_145a59404;
extern float DAT_145a59408;

void FUN_142a71280()
{
    DAT_145a59408 = DAT_145a59404;
}
}   // namespace f4m_142a71280

// @f4 0x142a712a0
namespace f4m_142a712a0 {
extern float DAT_145a593f8;
extern float DAT_145a593fc;

void FUN_142a712a0()
{
    DAT_145a593fc = DAT_145a593f8;
}
}   // namespace f4m_142a712a0

// @f4 0x142a712c0
namespace f4m_142a712c0 {
extern float DAT_145a593f8;
extern float DAT_145a59400;

void FUN_142a712c0()
{
    DAT_145a59400 = DAT_145a593f8;
}
}   // namespace f4m_142a712c0

// @f4 0x142a712e0
namespace f4m_142a712e0 {
extern unsigned char DAT_145a59458[];
void FUN_14085bd50(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc4ee0();

void FUN_142a712e0()
{
    FUN_14085bd50(DAT_145a59458);
    FUN_142936bcc(FUN_142bc4ee0);
}
}   // namespace f4m_142a712e0

// @f4 0x142a71300
namespace f4m_142a71300 {
extern float DAT_145a5940c;
extern float DAT_145a594d0;
extern float DAT_145a594d4;
extern float DAT_145a594d8;

void FUN_142a71300()
{
	DAT_145a594d0 = DAT_145a5940c;
	DAT_145a594d4 = DAT_145a5940c;
	DAT_145a594d8 = DAT_145a5940c;
}
}   // namespace f4m_142a71300

// @f4 0x142a71330
namespace f4m_142a71330 {
extern float DAT_14374dd30;
extern float DAT_145a594c0;
extern float DAT_145a594c4;
extern float DAT_145a594c8;

void FUN_142a71330()
{
	DAT_145a594c0 = DAT_14374dd30;
	DAT_145a594c4 = DAT_14374dd30;
	DAT_145a594c8 = DAT_14374dd30;
}
}   // namespace f4m_142a71330

// @f4 0x142a71360
namespace f4m_142a71360 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc50d0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a71360() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc50d0);
}
}   // namespace f4m_142a71360

// @f4 0x142a71390
namespace f4m_142a71390 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a71390()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a71390

// @f4 0x142a713a0
namespace f4m_142a713a0 {
void FUN_142bc5130();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a713a0()
{
    FUN_142936bcc(FUN_142bc5130);
}
}   // namespace f4m_142a713a0

// @f4 0x142a713b0
namespace f4m_142a713b0 {
void FUN_142bc5140();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a713b0()
{
    FUN_142936bcc(FUN_142bc5140);
}
}   // namespace f4m_142a713b0

// @f4 0x142a713c0
namespace f4m_142a713c0 {
void FUN_142bc5150();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a713c0()
{
    FUN_142936bcc(FUN_142bc5150);
}
}   // namespace f4m_142a713c0

// @f4 0x142a713d0
namespace f4m_142a713d0 {
extern uint32_t DAT_145a594e0;
extern uint32_t DAT_145a5c878;

void FUN_142a713d0()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a5c878 = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a713d0

// @f4 0x142a713f0
namespace f4m_142a713f0 {
extern unsigned char DAT_145a5c820[];
void FUN_1410013b0(void*, const char*, int);
void FUN_142936bcc(void (*)());
void FUN_142bc5160();

void FUN_142a713f0()
{
    FUN_1410013b0(DAT_145a5c820, "Disable Movement Request", 3);
    FUN_142936bcc(FUN_142bc5160);
}
}   // namespace f4m_142a713f0

// @f4 0x142a71420
namespace f4m_142a71420 {
extern float DAT_145a5c808;
extern float DAT_142c494e8;
extern float DAT_145a5c814;

void FUN_142a71420()
{
	DAT_145a5c814 = DAT_142c494e8 * DAT_145a5c808;
}
}   // namespace f4m_142a71420

// @f4 0x142a71440
namespace f4m_142a71440 {
extern float DAT_143753c44;
extern float DAT_145a5c808;

void FUN_142a71440()
{
    DAT_145a5c808 = DAT_143753c44;
}
}   // namespace f4m_142a71440

// @f4 0x142a71460
namespace f4m_142a71460 {
extern unsigned char DAT_145a5c800[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a71460()
{
	FUN_1414a5bf0(DAT_145a5c800, 0);
}
}   // namespace f4m_142a71460

// @f4 0x142a71470
namespace f4m_142a71470 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMovementRequest {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeMovementRequest DAT_145a5c838;
// vtable of CombatBehaviorTreeMovementRequest (src: RTTI)
extern const void* const DAT_142d0c818[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142bc5170();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "MovementRequest": dynamic initializer of the global CombatBehaviorTreeMovementRequest
void InitCombatBehaviorTreeMovementRequest()
{
    FUN_1410c9500(&DAT_145a5c838, "MovementRequest");
    DAT_145a5c838.vtable = DAT_142d0c818;
    FUN_142936bcc(DAT_142bc5170);
}
}   // namespace f4m_142a71470

// @f4 0x142a714b0
namespace f4m_142a714b0 {
extern float DAT_143753c78;
extern float DAT_145a5c81c;

float FUN_142a714b0()
{
    DAT_145a5c81c = 1.0f / DAT_143753c78;
    return 1.0f / DAT_143753c78;
}
}   // namespace f4m_142a714b0

// @f4 0x142a714d0
namespace f4m_142a714d0 {
extern float DAT_145a5c814;
extern float DAT_145a5c818;

void FUN_142a714d0()
{
    DAT_145a5c818 = DAT_145a5c814;
}
}   // namespace f4m_142a714d0

// @f4 0x142a714f0
namespace f4m_142a714f0 {
extern float DAT_145a5c808;
extern float DAT_145a5c80c;

void FUN_142a714f0()
{
    DAT_145a5c80c = DAT_145a5c808;
}
}   // namespace f4m_142a714f0

// @f4 0x142a71510
namespace f4m_142a71510 {
extern float DAT_145a5c808;
extern float DAT_145a5c810;

void FUN_142a71510()
{
    DAT_145a5c810 = DAT_145a5c808;
}
}   // namespace f4m_142a71510

// @f4 0x142a71530
namespace f4m_142a71530 {
extern unsigned char DAT_145a5c830[];
void FUN_140884280(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc51e0();

void FUN_142a71530()
{
    FUN_140884280(DAT_145a5c830);
    FUN_142936bcc(FUN_142bc51e0);
}
}   // namespace f4m_142a71530

// @f4 0x142a71550
namespace f4m_142a71550 {
extern float DAT_145a5c81c;
extern float DAT_145a5c860;
extern float DAT_145a5c864;
extern float DAT_145a5c868;

void FUN_142a71550()
{
	DAT_145a5c860 = DAT_145a5c81c;
	DAT_145a5c864 = DAT_145a5c81c;
	DAT_145a5c868 = DAT_145a5c81c;
}
}   // namespace f4m_142a71550

// @f4 0x142a71580
namespace f4m_142a71580 {
extern float DAT_143753c78;
extern float DAT_145a5c850;
extern float DAT_145a5c854;
extern float DAT_145a5c858;

void FUN_142a71580()
{
	DAT_145a5c850 = DAT_143753c78;
	DAT_145a5c854 = DAT_143753c78;
	DAT_145a5c858 = DAT_143753c78;
}
}   // namespace f4m_142a71580

// @f4 0x142a715b0
namespace f4m_142a715b0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc5240();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a715b0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc5240);
}
}   // namespace f4m_142a715b0

// @f4 0x142a715e0
namespace f4m_142a715e0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a715e0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a715e0

// @f4 0x142a715f0
namespace f4m_142a715f0 {
void FUN_142bc52a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a715f0()
{
    FUN_142936bcc(FUN_142bc52a0);
}
}   // namespace f4m_142a715f0

// @f4 0x142a71600
namespace f4m_142a71600 {
void FUN_142bc52b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a71600()
{
    FUN_142936bcc(FUN_142bc52b0);
}
}   // namespace f4m_142a71600

// @f4 0x142a71610
namespace f4m_142a71610 {
void FUN_142bc52c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a71610()
{
    FUN_142936bcc(FUN_142bc52c0);
}
}   // namespace f4m_142a71610

// @f4 0x142a71620
namespace f4m_142a71620 {
extern uint32_t DAT_145a594e0;
extern uint32_t DAT_145a5c970;

void FUN_142a71620()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a5c970 = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a71620

// @f4 0x142a71640
namespace f4m_142a71640 {
extern float DAT_145a5c908;
extern float DAT_142c494e8;
extern float DAT_145a5c914;

void FUN_142a71640()
{
	DAT_145a5c914 = DAT_142c494e8 * DAT_145a5c908;
}
}   // namespace f4m_142a71640

// @f4 0x142a71660
namespace f4m_142a71660 {
extern float DAT_143754458;
extern float DAT_145a5c908;

void FUN_142a71660()
{
    DAT_145a5c908 = DAT_143754458;
}
}   // namespace f4m_142a71660

// @f4 0x142a71680
namespace f4m_142a71680 {
extern unsigned char DAT_145a5c900[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a71680()
{
	FUN_1414a5bf0(DAT_145a5c900, 0);
}
}   // namespace f4m_142a71680

// @f4 0x142a71690
namespace f4m_142a71690 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeGrenade {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeGrenade DAT_145a5c930;
// vtable of CombatBehaviorTreeGrenade (src: RTTI)
extern const void* const DAT_142d0ce90[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142bc52d0();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "Grenade": dynamic initializer of the global CombatBehaviorTreeGrenade
void InitCombatBehaviorTreeGrenade()
{
    FUN_1410c9500(&DAT_145a5c930, "Grenade");
    DAT_145a5c930.vtable = DAT_142d0ce90;
    FUN_142936bcc(DAT_142bc52d0);
}
}   // namespace f4m_142a71690

// @f4 0x142a716d0
namespace f4m_142a716d0 {
struct Blackboard;
struct TimestampKey
{
    const void* dispatch;
};

extern TimestampKey DAT_145a5c920;
extern const void* const DAT_142d0ce28[];
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_141001360(TimestampKey* key, const char* name);
Blackboard* FUN_14088d9d0();
void FUN_141001b70(Blackboard* blackboard, TimestampKey* key);
int FUN_142936bcc(void (*cleanup)());
void DAT_142bc52e0();

int FUN_142a716d0()
{
    FUN_141001360(&DAT_145a5c920, "LastGrenadeThrowTimeStamp");
    DAT_145a5c920.dispatch = DAT_142d0ce28;

    int32_t* context = &DAT_146a8c9c0;
    const int32_t previous = DAT_146a8c9c0;
    *context = 0x71;
    FUN_141001b70(FUN_14088d9d0(), &DAT_145a5c920);
    *context = previous;

    return FUN_142936bcc(DAT_142bc52e0);
}
}   // namespace f4m_142a716d0

// @f4 0x142a71750
namespace f4m_142a71750 {
extern float DAT_14375448c;
extern float DAT_145a5c91c;

float FUN_142a71750()
{
    DAT_145a5c91c = 1.0f / DAT_14375448c;
    return 1.0f / DAT_14375448c;
}
}   // namespace f4m_142a71750

// @f4 0x142a71770
namespace f4m_142a71770 {
extern float DAT_145a5c914;
extern float DAT_145a5c918;

void FUN_142a71770()
{
    DAT_145a5c918 = DAT_145a5c914;
}
}   // namespace f4m_142a71770

// @f4 0x142a71790
namespace f4m_142a71790 {
extern float DAT_145a5c908;
extern float DAT_145a5c90c;

void FUN_142a71790()
{
    DAT_145a5c90c = DAT_145a5c908;
}
}   // namespace f4m_142a71790

// @f4 0x142a717b0
namespace f4m_142a717b0 {
extern float DAT_145a5c908;
extern float DAT_145a5c910;

void FUN_142a717b0()
{
    DAT_145a5c910 = DAT_145a5c908;
}
}   // namespace f4m_142a717b0

// @f4 0x142a717d0
namespace f4m_142a717d0 {
extern float DAT_145a5c91c;
extern float DAT_145a5c960;
extern float DAT_145a5c964;
extern float DAT_145a5c968;

void FUN_142a717d0()
{
	DAT_145a5c960 = DAT_145a5c91c;
	DAT_145a5c964 = DAT_145a5c91c;
	DAT_145a5c968 = DAT_145a5c91c;
}
}   // namespace f4m_142a717d0

// @f4 0x142a71800
namespace f4m_142a71800 {
extern const float DAT_14375448c;
extern float DAT_145a5c950;
extern float DAT_145a5c954;
extern float DAT_145a5c958;

void FUN_142a71800()
{
    const float initialValue = DAT_14375448c;
    DAT_145a5c950 = initialValue;
    DAT_145a5c954 = initialValue;
    DAT_145a5c958 = initialValue;
}
}   // namespace f4m_142a71800

// @f4 0x142a71830
namespace f4m_142a71830 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc53c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a71830() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc53c0);
}
}   // namespace f4m_142a71830

// @f4 0x142a71860
namespace f4m_142a71860 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a71860()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a71860

// @f4 0x142a71870
namespace f4m_142a71870 {
void FUN_142bc5420();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a71870()
{
    FUN_142936bcc(FUN_142bc5420);
}
}   // namespace f4m_142a71870

// @f4 0x142a71880
namespace f4m_142a71880 {
void FUN_142bc5430();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a71880()
{
    FUN_142936bcc(FUN_142bc5430);
}
}   // namespace f4m_142a71880

// @f4 0x142a71890
namespace f4m_142a71890 {
void FUN_142bc5440();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a71890()
{
    FUN_142936bcc(FUN_142bc5440);
}
}   // namespace f4m_142a71890

// @f4 0x142a718a0
namespace f4m_142a718a0 {
extern uint32_t DAT_145a594e0;
extern uint32_t DAT_145a5cad8;

void FUN_142a718a0()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a5cad8 = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a718a0

// @f4 0x142a718c0
namespace f4m_142a718c0 {
extern float DAT_145a5ca78;
extern float DAT_142c494e8;
extern float DAT_145a5ca84;

void FUN_142a718c0()
{
	DAT_145a5ca84 = DAT_142c494e8 * DAT_145a5ca78;
}
}   // namespace f4m_142a718c0

// @f4 0x142a718e0
namespace f4m_142a718e0 {
extern float DAT_145a5ca78;
extern float DAT_142c54434;
extern float DAT_145a5caac;

void FUN_142a718e0()
{
	DAT_145a5caac = DAT_142c54434 * DAT_145a5ca78;
}
}   // namespace f4m_142a718e0

// @f4 0x142a71900
namespace f4m_142a71900 {
extern float DAT_143754ac4;
extern float DAT_145a5ca78;

void FUN_142a71900()
{
    DAT_145a5ca78 = DAT_143754ac4;
}
}   // namespace f4m_142a71900

// @f4 0x142a71920
namespace f4m_142a71920 {
extern float DAT_145a5ca78;
extern float DAT_142c9737c;
extern float DAT_145a5caa8;

void FUN_142a71920()
{
	DAT_145a5caa8 = DAT_142c9737c * DAT_145a5ca78;
}
}   // namespace f4m_142a71920

// @f4 0x142a71940
namespace f4m_142a71940 {
extern unsigned char DAT_145a5ca70[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a71940()
{
	FUN_1414a5bf0(DAT_145a5ca70, 0);
}
}   // namespace f4m_142a71940

// @f4 0x142a71950
namespace f4m_142a71950 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeGun {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeGun DAT_145a5ca90;
// vtable of CombatBehaviorTreeGun (src: RTTI)
extern const void* const DAT_142d0d488[];
// tree name "Gun"
extern const char DAT_142c53014[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142bc5450();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "Gun": dynamic initializer of the global CombatBehaviorTreeGun
void InitCombatBehaviorTreeGun()
{
    FUN_1410c9500(&DAT_145a5ca90, DAT_142c53014);
    DAT_145a5ca90.vtable = DAT_142d0d488;
    FUN_142936bcc(DAT_142bc5450);
}
}   // namespace f4m_142a71950

// @f4 0x142a71990
namespace f4m_142a71990 {
extern float DAT_143754af8;
extern float DAT_145a5ca8c;

float FUN_142a71990()
{
    DAT_145a5ca8c = 1.0f / DAT_143754af8;
    return 1.0f / DAT_143754af8;
}
}   // namespace f4m_142a71990

// @f4 0x142a719b0
namespace f4m_142a719b0 {
extern float DAT_145a5ca84;
extern float DAT_145a5ca88;

void FUN_142a719b0()
{
    DAT_145a5ca88 = DAT_145a5ca84;
}
}   // namespace f4m_142a719b0

// @f4 0x142a719d0
namespace f4m_142a719d0 {
extern float DAT_145a5ca78;
extern float DAT_145a5ca7c;

void FUN_142a719d0()
{
    DAT_145a5ca7c = DAT_145a5ca78;
}
}   // namespace f4m_142a719d0

// @f4 0x142a719f0
namespace f4m_142a719f0 {
extern float DAT_145a5ca78;
extern float DAT_145a5ca80;

void FUN_142a719f0()
{
    DAT_145a5ca80 = DAT_145a5ca78;
}
}   // namespace f4m_142a719f0

// @f4 0x142a71a10
namespace f4m_142a71a10 {
extern float DAT_145a5ca8c;
extern float DAT_145a5cac0;
extern float DAT_145a5cac4;
extern float DAT_145a5cac8;

void FUN_142a71a10()
{
	DAT_145a5cac0 = DAT_145a5ca8c;
	DAT_145a5cac4 = DAT_145a5ca8c;
	DAT_145a5cac8 = DAT_145a5ca8c;
}
}   // namespace f4m_142a71a10

// @f4 0x142a71a40
namespace f4m_142a71a40 {
extern float DAT_143754af8;
extern float DAT_145a5cab0;
extern float DAT_145a5cab4;
extern float DAT_145a5cab8;

void FUN_142a71a40()
{
	DAT_145a5cab0 = DAT_143754af8;
	DAT_145a5cab4 = DAT_143754af8;
	DAT_145a5cab8 = DAT_143754af8;
}
}   // namespace f4m_142a71a40

// @f4 0x142a71a70
namespace f4m_142a71a70 {
struct HandleTarget;

struct HandleEntry
{
    HandleTarget* target;
    uint32_t generation;
    uint32_t state;
};

enum { kHandleCount = 0x200000 };
extern HandleEntry DAT_1438cd038[kHandleCount];

void FUN_142bc5590();
void FUN_142936bcc(void (*cleanup)());

void FUN_142a71a70()
{
    int remaining = kHandleCount - 1;
    HandleEntry* entry = DAT_1438cd038;
    do
    {
        --remaining;
        entry->target = 0;
        ++entry;
    } while (remaining >= 0);
    return FUN_142936bcc(FUN_142bc5590);
}
}   // namespace f4m_142a71a70

// @f4 0x142a71aa0
namespace f4m_142a71aa0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a71aa0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a71aa0

// @f4 0x142a71ab0
namespace f4m_142a71ab0 {
__int64 __fastcall FUN_142936bcc(__int64);
__int64 __fastcall FUN_142bc55f0(void);

__int64 __fastcall FUN_142a71ab0()
{
  return FUN_142936bcc((__int64)FUN_142bc55f0);
}
}   // namespace f4m_142a71ab0

// @f4 0x142a71ac0
namespace f4m_142a71ac0 {
void FUN_142bc5600();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a71ac0()
{
    FUN_142936bcc(FUN_142bc5600);
}
}   // namespace f4m_142a71ac0

// @f4 0x142a71ad0
namespace f4m_142a71ad0 {
void FUN_142bc5610();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a71ad0()
{
    FUN_142936bcc(FUN_142bc5610);
}
}   // namespace f4m_142a71ad0

// @f4 0x142a71ae0
namespace f4m_142a71ae0 {
extern float DAT_145a5cbd8;
extern float DAT_142c494e8;
extern float DAT_145a5cbe4;

void FUN_142a71ae0()
{
	DAT_145a5cbe4 = DAT_142c494e8 * DAT_145a5cbd8;
}
}   // namespace f4m_142a71ae0

// @f4 0x142a71b00
namespace f4m_142a71b00 {
extern float DAT_1437556b0;
extern float DAT_145a5cbd8;

void FUN_142a71b00()
{
    DAT_145a5cbd8 = DAT_1437556b0;
}
}   // namespace f4m_142a71b00

// @f4 0x142a71b20
namespace f4m_142a71b20 {
extern unsigned char DAT_145a5cbd0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a71b20()
{
	FUN_1414a5bf0(DAT_145a5cbd0, 0);
}
}   // namespace f4m_142a71b20

// @f4 0x142a71b30
namespace f4m_142a71b30 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeThrow {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeThrow DAT_145a5cbf0;
// vtable of CombatBehaviorTreeThrow (src: RTTI)
extern const void* const DAT_142d0e070[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142bc5620();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "Throw": dynamic initializer of the global CombatBehaviorTreeThrow
void InitCombatBehaviorTreeThrow()
{
    FUN_1410c9500(&DAT_145a5cbf0, "Throw");
    DAT_145a5cbf0.vtable = DAT_142d0e070;
    FUN_142936bcc(DAT_142bc5620);
}
}   // namespace f4m_142a71b30

// @f4 0x142a71b70
namespace f4m_142a71b70 {
extern float DAT_1437556e4;
extern float DAT_145a5cbec;

// Cache the reciprocal of the current scale.
void FUN_142a71b70()
{
    DAT_145a5cbec = 1.0f / DAT_1437556e4;
}
}   // namespace f4m_142a71b70

// @f4 0x142a71b90
namespace f4m_142a71b90 {
extern float DAT_145a5cbe4;
extern float DAT_145a5cbe8;

void FUN_142a71b90()
{
    DAT_145a5cbe8 = DAT_145a5cbe4;
}
}   // namespace f4m_142a71b90

// @f4 0x142a71bb0
namespace f4m_142a71bb0 {
extern float DAT_145a5cbd8;
extern float DAT_145a5cbdc;

void FUN_142a71bb0()
{
    DAT_145a5cbdc = DAT_145a5cbd8;
}
}   // namespace f4m_142a71bb0

// @f4 0x142a71bd0
namespace f4m_142a71bd0 {
extern float DAT_145a5cbd8;
extern float DAT_145a5cbe0;

void FUN_142a71bd0()
{
    DAT_145a5cbe0 = DAT_145a5cbd8;
}
}   // namespace f4m_142a71bd0

// @f4 0x142a71bf0
namespace f4m_142a71bf0 {
extern float DAT_145a5cbec;
extern float DAT_145a5cc20;
extern float DAT_145a5cc24;
extern float DAT_145a5cc28;

void FUN_142a71bf0()
{
	DAT_145a5cc20 = DAT_145a5cbec;
	DAT_145a5cc24 = DAT_145a5cbec;
	DAT_145a5cc28 = DAT_145a5cbec;
}
}   // namespace f4m_142a71bf0

// @f4 0x142a71c20
namespace f4m_142a71c20 {
extern float DAT_1437556e4;
extern float DAT_145a5cc10;
extern float DAT_145a5cc14;
extern float DAT_145a5cc18;

void FUN_142a71c20()
{
	DAT_145a5cc10 = DAT_1437556e4;
	DAT_145a5cc14 = DAT_1437556e4;
	DAT_145a5cc18 = DAT_1437556e4;
}
}   // namespace f4m_142a71c20

// @f4 0x142a71c50
namespace f4m_142a71c50 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc56b0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a71c50() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc56b0);
}
}   // namespace f4m_142a71c50

// @f4 0x142a71c80
namespace f4m_142a71c80 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a71c80()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a71c80

// @f4 0x142a71c90
namespace f4m_142a71c90 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5710;

void FUN_142a71c90()
{
    FUN_142936bcc(&DAT_142bc5710);
}
}   // namespace f4m_142a71c90

// @f4 0x142a71ca0
namespace f4m_142a71ca0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5720;

void FUN_142a71ca0()
{
    FUN_142936bcc(&DAT_142bc5720);
}
}   // namespace f4m_142a71ca0

// @f4 0x142a71cb0
namespace f4m_142a71cb0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5730;

void FUN_142a71cb0()
{
    FUN_142936bcc(&DAT_142bc5730);
}
}   // namespace f4m_142a71cb0

// @f4 0x142a71cc0
namespace f4m_142a71cc0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5740;

void FUN_142a71cc0()
{
    FUN_142936bcc(&DAT_142bc5740);
}
}   // namespace f4m_142a71cc0

// @f4 0x142a71cd0
namespace f4m_142a71cd0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5750;

void FUN_142a71cd0()
{
    FUN_142936bcc(&DAT_142bc5750);
}
}   // namespace f4m_142a71cd0

// @f4 0x142a71ce0
namespace f4m_142a71ce0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5760;

void FUN_142a71ce0()
{
    FUN_142936bcc(&DAT_142bc5760);
}
}   // namespace f4m_142a71ce0

// @f4 0x142a71cf0
namespace f4m_142a71cf0 {
// Global counter pair at fixed executor addresses.
extern uint32_t DAT_145a594e0;
extern uint32_t DAT_145a594e4;

// Advances the counter, recording the previous value.
void FUN_142a71cf0() {
    DAT_145a594e4 = DAT_145a594e0++;
}
}   // namespace f4m_142a71cf0

// @f4 0x142a71d10
namespace f4m_142a71d10 {
extern int32_t DAT_145a594e0;
extern int32_t DAT_145a5ccf4;

// Snapshots the global counter and advances it by one.
// src: reasoned name from behaviour (post-increment of a global counter)
void AdvanceGlobalCounter() {
    int32_t previous = DAT_145a594e0;
    DAT_145a5ccf4 = previous;
    DAT_145a594e0 = previous + 1;
}
}   // namespace f4m_142a71d10

// @f4 0x142a71d30
namespace f4m_142a71d30 {
extern uint32_t DAT_145a594e0;
extern uint32_t DAT_145a594ec;

void FUN_142a71d30()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a594ec = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a71d30

// @f4 0x142a71d50
namespace f4m_142a71d50 {
extern uint32_t DAT_145a594e0;
extern uint32_t DAT_145a5ccf0;

void FUN_142a71d50()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a5ccf0 = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a71d50

// @f4 0x142a71d70
namespace f4m_142a71d70 {
extern uint32_t DAT_145a594e0;
extern uint32_t DAT_145a5ccec;

void FUN_142a71d70()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a5ccec = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a71d70

// @f4 0x142a71d90
namespace f4m_142a71d90 {
extern uint32_t DAT_145a594e0;
extern uint32_t DAT_145a5cce8;

void FUN_142a71d90()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a5cce8 = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a71d90

// @f4 0x142a71db0
namespace f4m_142a71db0 {
extern unsigned char DAT_145a5cca8[];
void FUN_1410013b0(void*, const char*, int);
void FUN_142936bcc(void (*)());
void FUN_142bc5770();

void FUN_142a71db0()
{
    FUN_1410013b0(DAT_145a5cca8, "Can Tunnel", 0);
    FUN_142936bcc(FUN_142bc5770);
}
}   // namespace f4m_142a71db0

// @f4 0x142a71de0
namespace f4m_142a71de0 {
extern float DAT_145a5cc88;
extern float DAT_142c494e8;
extern float DAT_145a5cc94;

void FUN_142a71de0()
{
	DAT_145a5cc94 = DAT_142c494e8 * DAT_145a5cc88;
}
}   // namespace f4m_142a71de0

// @f4 0x142a71e00
namespace f4m_142a71e00 {
extern float DAT_1437559f8;
extern float DAT_145a5cc88;

void FUN_142a71e00()
{
    DAT_145a5cc88 = DAT_1437559f8;
}
}   // namespace f4m_142a71e00

// @f4 0x142a71e20
namespace f4m_142a71e20 {
extern float DAT_145a5cc88;
extern float DAT_142c66a6c;
extern float DAT_145a5cca4;

void FUN_142a71e20()
{
	DAT_145a5cca4 = DAT_142c66a6c * DAT_145a5cc88;
}
}   // namespace f4m_142a71e20

// @f4 0x142a71e40
namespace f4m_142a71e40 {
extern unsigned char DAT_145a5cc80[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a71e40()
{
	FUN_1414a5bf0(DAT_145a5cc80, 0);
}
}   // namespace f4m_142a71e40

// src/f4staging/f4blk_142ab0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142abe000
namespace f4m_142abe000 {
extern float DAT_145ad972c;
extern float DAT_145ad9770;
extern float DAT_145ad9774;
extern float DAT_145ad9778;

void FUN_142abe000()
{
	DAT_145ad9770 = DAT_145ad972c;
	DAT_145ad9774 = DAT_145ad972c;
	DAT_145ad9778 = DAT_145ad972c;
}
}   // namespace f4m_142abe000

// @f4 0x142abe030
namespace f4m_142abe030 {
extern float DAT_1437dda80;
extern float DAT_145ad9760;
extern float DAT_145ad9764;
extern float DAT_145ad9768;

void FUN_142abe030()
{
	DAT_145ad9760 = DAT_1437dda80;
	DAT_145ad9764 = DAT_1437dda80;
	DAT_145ad9768 = DAT_1437dda80;
}
}   // namespace f4m_142abe030

// @f4 0x142abe060
namespace f4m_142abe060 {
extern unsigned char DAT_1438cd038[];
void FUN_142bec840();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abe060() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bec840);
}
}   // namespace f4m_142abe060

// @f4 0x142abe090
namespace f4m_142abe090 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abe090()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abe090

// @f4 0x142abe0a0
namespace f4m_142abe0a0 {
void FUN_142936bcc(void (*)());
void FUN_142bec8a0();

void FUN_142abe0a0()
{
    FUN_142936bcc(FUN_142bec8a0);
}
}   // namespace f4m_142abe0a0

// @f4 0x142abe0b0
namespace f4m_142abe0b0 {
void FUN_142936bcc(void (*)());
void FUN_142bec8b0();

void FUN_142abe0b0()
{
    FUN_142936bcc(FUN_142bec8b0);
}
}   // namespace f4m_142abe0b0

// @f4 0x142abe0c0
namespace f4m_142abe0c0 {
void FUN_142936bcc(void (*)());
void FUN_142bec8c0();

void FUN_142abe0c0()
{
    FUN_142936bcc(FUN_142bec8c0);
}
}   // namespace f4m_142abe0c0

// @f4 0x142abe0d0
namespace f4m_142abe0d0 {
extern float DAT_145ad9888;
extern float DAT_145ad9894;

// Derives one global setting from another at startup.
void FUN_142abe0d0()
{
    DAT_145ad9894 = DAT_145ad9888 * 15.0f;
}
}   // namespace f4m_142abe0d0

// @f4 0x142abe0f0
namespace f4m_142abe0f0 {
extern float DAT_1437dea44;
extern float DAT_145ad9888;

void FUN_142abe0f0()
{
    DAT_145ad9888 = DAT_1437dea44;
}
}   // namespace f4m_142abe0f0

// @f4 0x142abe110
namespace f4m_142abe110 {
extern unsigned char DAT_145ad9880[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abe110()
{
	FUN_1414a5bf0(DAT_145ad9880, 0);
}
}   // namespace f4m_142abe110

// @f4 0x142abe120
namespace f4m_142abe120 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeLowCombat {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeLowCombat DAT_145ad98a0;
// vtable of CombatBehaviorTreeLowCombat (src: RTTI)
extern const void* const DAT_142d70890[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142bec8d0();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "LowCombat": dynamic initializer of the global CombatBehaviorTreeLowCombat
void InitCombatBehaviorTreeLowCombat()
{
    FUN_1410c9500(&DAT_145ad98a0, "LowCombat");
    DAT_145ad98a0.vtable = DAT_142d70890;
    FUN_142936bcc(DAT_142bec8d0);
}
}   // namespace f4m_142abe120

// @f4 0x142abe160
namespace f4m_142abe160 {
extern float DAT_1437dea78;
extern float DAT_145ad989c;

// Derives one global setting from another at startup.
void FUN_142abe160()
{
    DAT_145ad989c = 1.0f / DAT_1437dea78;
}
}   // namespace f4m_142abe160

// @f4 0x142abe180
namespace f4m_142abe180 {
extern float DAT_145ad9894;
extern float DAT_145ad9898;

void FUN_142abe180()
{
    DAT_145ad9898 = DAT_145ad9894;
}
}   // namespace f4m_142abe180

// @f4 0x142abe1a0
namespace f4m_142abe1a0 {
extern float DAT_145ad9888;
extern float DAT_145ad988c;

void FUN_142abe1a0()
{
    DAT_145ad988c = DAT_145ad9888;
}
}   // namespace f4m_142abe1a0

// @f4 0x142abe1c0
namespace f4m_142abe1c0 {
extern float DAT_145ad9888;
extern float DAT_145ad9890;

void FUN_142abe1c0()
{
    DAT_145ad9890 = DAT_145ad9888;
}
}   // namespace f4m_142abe1c0

// @f4 0x142abe1e0
namespace f4m_142abe1e0 {
extern float DAT_145ad989c;
extern float DAT_145ad98d0;
extern float DAT_145ad98d4;
extern float DAT_145ad98d8;

void FUN_142abe1e0()
{
	DAT_145ad98d0 = DAT_145ad989c;
	DAT_145ad98d4 = DAT_145ad989c;
	DAT_145ad98d8 = DAT_145ad989c;
}
}   // namespace f4m_142abe1e0

// @f4 0x142abe210
namespace f4m_142abe210 {
extern float DAT_1437dea78;
extern float DAT_145ad98c0;
extern float DAT_145ad98c4;
extern float DAT_145ad98c8;

void FUN_142abe210()
{
	DAT_145ad98c0 = DAT_1437dea78;
	DAT_145ad98c4 = DAT_1437dea78;
	DAT_145ad98c8 = DAT_1437dea78;
}
}   // namespace f4m_142abe210

// @f4 0x142abe240
namespace f4m_142abe240 {
extern unsigned char DAT_1438cd038[];
void FUN_142bec910();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abe240() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bec910);
}
}   // namespace f4m_142abe240

// @f4 0x142abe270
namespace f4m_142abe270 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abe270()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abe270

// @f4 0x142abe280
namespace f4m_142abe280 {
void FUN_142936bcc(void (*)());
void FUN_142bec970();

void FUN_142abe280()
{
    FUN_142936bcc(FUN_142bec970);
}
}   // namespace f4m_142abe280

// @f4 0x142abe290
namespace f4m_142abe290 {
void FUN_142936bcc(void (*)());
void FUN_142bec980();

void FUN_142abe290()
{
    FUN_142936bcc(FUN_142bec980);
}
}   // namespace f4m_142abe290

// @f4 0x142abe2a0
namespace f4m_142abe2a0 {
void FUN_142936bcc(void (*)());
void FUN_142bec990();

void FUN_142abe2a0()
{
    FUN_142936bcc(FUN_142bec990);
}
}   // namespace f4m_142abe2a0

// @f4 0x142abe2b0
namespace f4m_142abe2b0 {
void FUN_142936bcc(void (*)());
void FUN_142bec9a0();

void FUN_142abe2b0()
{
    FUN_142936bcc(FUN_142bec9a0);
}
}   // namespace f4m_142abe2b0

// @f4 0x142abe2c0
namespace f4m_142abe2c0 {
extern float DAT_145ad9908;
extern float DAT_145ad9914;

// Derives one global setting from another at startup.
void FUN_142abe2c0()
{
    DAT_145ad9914 = DAT_145ad9908 * 15.0f;
}
}   // namespace f4m_142abe2c0

// @f4 0x142abe2e0
namespace f4m_142abe2e0 {
extern float DAT_1437df0c0;
extern float DAT_145ad9908;

void FUN_142abe2e0()
{
    DAT_145ad9908 = DAT_1437df0c0;
}
}   // namespace f4m_142abe2e0

// @f4 0x142abe300
namespace f4m_142abe300 {
extern unsigned char DAT_145ad9900[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abe300()
{
	FUN_1414a5bf0(DAT_145ad9900, 0);
}
}   // namespace f4m_142abe300

// @f4 0x142abe310
namespace f4m_142abe310 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMagic {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeMagic DAT_145ad9920;
// vtable of CombatBehaviorTreeMagic (src: RTTI)
extern const void* const DAT_142d70dc8[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142bec9b0();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "Magic": dynamic initializer of the global CombatBehaviorTreeMagic
void InitCombatBehaviorTreeMagic()
{
    FUN_1410c9500(&DAT_145ad9920, "Magic");
    DAT_145ad9920.vtable = DAT_142d70dc8;
    FUN_142936bcc(DAT_142bec9b0);
}
}   // namespace f4m_142abe310

// @f4 0x142abe350
namespace f4m_142abe350 {
extern float DAT_1437df0f4;
extern float DAT_145ad991c;

// Derives one global setting from another at startup.
void FUN_142abe350()
{
    DAT_145ad991c = 1.0f / DAT_1437df0f4;
}
}   // namespace f4m_142abe350

// @f4 0x142abe370
namespace f4m_142abe370 {
extern float DAT_145ad9914;
extern float DAT_145ad9918;

void FUN_142abe370()
{
    DAT_145ad9918 = DAT_145ad9914;
}
}   // namespace f4m_142abe370

// @f4 0x142abe390
namespace f4m_142abe390 {
extern float DAT_145ad9908;
extern float DAT_145ad990c;

void FUN_142abe390()
{
    DAT_145ad990c = DAT_145ad9908;
}
}   // namespace f4m_142abe390

// @f4 0x142abe3b0
namespace f4m_142abe3b0 {
extern float DAT_145ad9908;
extern float DAT_145ad9910;

void FUN_142abe3b0()
{
    DAT_145ad9910 = DAT_145ad9908;
}
}   // namespace f4m_142abe3b0

// @f4 0x142abe3d0
namespace f4m_142abe3d0 {
extern float DAT_145ad991c;
extern float DAT_145ad9950;
extern float DAT_145ad9954;
extern float DAT_145ad9958;

void FUN_142abe3d0()
{
	DAT_145ad9950 = DAT_145ad991c;
	DAT_145ad9954 = DAT_145ad991c;
	DAT_145ad9958 = DAT_145ad991c;
}
}   // namespace f4m_142abe3d0

// @f4 0x142abe400
namespace f4m_142abe400 {
extern float DAT_1437df0f4;
extern float DAT_145ad9940;
extern float DAT_145ad9944;
extern float DAT_145ad9948;

void FUN_142abe400()
{
	DAT_145ad9940 = DAT_1437df0f4;
	DAT_145ad9944 = DAT_1437df0f4;
	DAT_145ad9948 = DAT_1437df0f4;
}
}   // namespace f4m_142abe400

// @f4 0x142abe430
namespace f4m_142abe430 {
extern unsigned char DAT_1438cd038[];
void FUN_142beca70();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abe430() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142beca70);
}
}   // namespace f4m_142abe430

// @f4 0x142abe460
namespace f4m_142abe460 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abe460()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abe460

// @f4 0x142abe470
namespace f4m_142abe470 {
void FUN_142936bcc(void (*)());
void FUN_142becad0();

void FUN_142abe470()
{
    FUN_142936bcc(FUN_142becad0);
}
}   // namespace f4m_142abe470

// @f4 0x142abe480
namespace f4m_142abe480 {
void FUN_142936bcc(void (*)());
void FUN_142becae0();

void FUN_142abe480()
{
    FUN_142936bcc(FUN_142becae0);
}
}   // namespace f4m_142abe480

// @f4 0x142abe490
namespace f4m_142abe490 {
void FUN_142936bcc(void (*)());
void FUN_142becaf0();

void FUN_142abe490()
{
    FUN_142936bcc(FUN_142becaf0);
}
}   // namespace f4m_142abe490

// @f4 0x142abe4a0
namespace f4m_142abe4a0 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t DAT_145ad6270;

extern "C" uint32_t FUN_142abe4a0()
{
    uint32_t value = DAT_145a594e0;
    DAT_145ad6270 = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142abe4a0

// @f4 0x142abe4c0
namespace f4m_142abe4c0 {
extern char DAT_142d71610;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad99f0;
extern char DAT_142d0ce28;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142becb00();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142abe4c0() {
    FUN_141001360(&DAT_145ad99f0, &DAT_142d71610);
    DAT_145ad99f0.vtable = &DAT_142d0ce28;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad99f0);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142becb00);
}
}   // namespace f4m_142abe4c0

// @f4 0x142abe540
namespace f4m_142abe540 {
extern float DAT_145ad99d8;
extern float DAT_145ad99e4;

// Derives one global setting from another at startup.
void FUN_142abe540()
{
    DAT_145ad99e4 = DAT_145ad99d8 * 15.0f;
}
}   // namespace f4m_142abe540

// @f4 0x142abe560
namespace f4m_142abe560 {
extern float DAT_145ad99d8;
extern float DAT_145ad9a20;

// Derives one global setting from another at startup.
void FUN_142abe560()
{
    DAT_145ad9a20 = DAT_145ad99d8 * 180.0f;
}
}   // namespace f4m_142abe560

// @f4 0x142abe580
namespace f4m_142abe580 {
extern float DAT_1437df7c0;
extern float DAT_145ad99d8;

void FUN_142abe580()
{
    DAT_145ad99d8 = DAT_1437df7c0;
}
}   // namespace f4m_142abe580

// @f4 0x142abe5a0
namespace f4m_142abe5a0 {
extern unsigned char DAT_145ad99d0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abe5a0()
{
	FUN_1414a5bf0(DAT_145ad99d0, 0);
}
}   // namespace f4m_142abe5a0

// @f4 0x142abe5b0
namespace f4m_142abe5b0 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMelee {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeMelee DAT_145ad9a08;
// vtable of CombatBehaviorTreeMelee (src: RTTI)
extern const void* const DAT_142d716c0[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142becb10();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "Melee": dynamic initializer of the global CombatBehaviorTreeMelee
void InitCombatBehaviorTreeMelee()
{
    FUN_1410c9500(&DAT_145ad9a08, "Melee");
    DAT_145ad9a08.vtable = DAT_142d716c0;
    FUN_142936bcc(DAT_142becb10);
}
}   // namespace f4m_142abe5b0

// @f4 0x142abe5f0
namespace f4m_142abe5f0 {
extern void* DAT_145ad9a28;
extern uint32_t DAT_145ad9a38;
extern unsigned char DAT_142d71788[];

void FUN_141001360(void* member, const char* name);
void FUN_142becb20();
void FUN_142936bcc(void (*destroy)());

struct MeleeBlackboardMembers
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase members;
    uint32_t alignment;
    uint32_t storageSize;
};

MeleeBlackboardMembers* FUN_1410f6ed0();

static inline void RegisterBlackboardMember(MeleeBlackboardMembers* owner, void** timer,
                                             uint32_t& offset)
{
    const uint32_t needed = owner->storageSize + 0x70;
    const uint32_t aligned = (needed + 3) & ~3u;
    offset = aligned;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&owner->allocator);
    const uint32_t index = owner->members.AddUninitialized(functor, owner->allocator.capacity, 8);
    if (index != static_cast<uint32_t>(-1))
    {
        void*** entries = static_cast<void***>(owner->allocator.data);
        void*** entry = entries + index;
        if (entry != nullptr)
            *entry = timer;
    }
    owner->storageSize += (aligned - needed) + 8;
}

// src: PC_PDB_2019 0x142abe5f0
void InitSpecialAttackRestrictionTimer()
{
    void** timer = &DAT_145ad9a28;
    FUN_141001360(timer, "SpecialAttackRestrictionTimer");
    DAT_145ad9a38 = 0;
    DAT_145ad9a28 = DAT_142d71788;

    RegisterBlackboardMember(FUN_1410f6ed0(), timer, DAT_145ad9a38);
    FUN_142936bcc(FUN_142becb20);
}
}   // namespace f4m_142abe5f0

// @f4 0x142abe6c0
namespace f4m_142abe6c0 {
extern float DAT_1437df7f4;
extern float DAT_145ad99ec;

// Derives one global setting from another at startup.
void FUN_142abe6c0()
{
    DAT_145ad99ec = 1.0f / DAT_1437df7f4;
}
}   // namespace f4m_142abe6c0

// @f4 0x142abe6e0
namespace f4m_142abe6e0 {
extern float DAT_145ad99e4;
extern float DAT_145ad99e8;

void FUN_142abe6e0()
{
    DAT_145ad99e8 = DAT_145ad99e4;
}
}   // namespace f4m_142abe6e0

// @f4 0x142abe700
namespace f4m_142abe700 {
extern float DAT_145ad99d8;
extern float DAT_145ad99dc;

void FUN_142abe700()
{
    DAT_145ad99dc = DAT_145ad99d8;
}
}   // namespace f4m_142abe700

// @f4 0x142abe720
namespace f4m_142abe720 {
extern float DAT_145ad99d8;
extern float DAT_145ad99e0;

void FUN_142abe720()
{
    DAT_145ad99e0 = DAT_145ad99d8;
}
}   // namespace f4m_142abe720

// @f4 0x142abe740
namespace f4m_142abe740 {
struct GlobalObject;
extern GlobalObject DAT_145ad9a00;
void FUN_14116a0b0(GlobalObject* object);
void FUN_142becb30();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142abe740()
{
    FUN_14116a0b0(&DAT_145ad9a00);
    return FUN_142936bcc(FUN_142becb30);
}
}   // namespace f4m_142abe740

// @f4 0x142abe760
namespace f4m_142abe760 {
extern float DAT_145ad99ec;
extern float DAT_145ad9a50;
extern float DAT_145ad9a54;
extern float DAT_145ad9a58;

void FUN_142abe760()
{
	DAT_145ad9a50 = DAT_145ad99ec;
	DAT_145ad9a54 = DAT_145ad99ec;
	DAT_145ad9a58 = DAT_145ad99ec;
}
}   // namespace f4m_142abe760

// @f4 0x142abe790
namespace f4m_142abe790 {
extern float DAT_1437df7f4;
extern float DAT_145ad9a40;
extern float DAT_145ad9a44;
extern float DAT_145ad9a48;

void FUN_142abe790()
{
	DAT_145ad9a40 = DAT_1437df7f4;
	DAT_145ad9a44 = DAT_1437df7f4;
	DAT_145ad9a48 = DAT_1437df7f4;
}
}   // namespace f4m_142abe790

// @f4 0x142abe7c0
namespace f4m_142abe7c0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142becb70();
void FUN_142936bcc(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry DAT_1438cd038[];

void FUN_142abe7c0()
{
    int count = 0x1fffff;
    Entry* entry = DAT_1438cd038;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    FUN_142936bcc(FUN_142becb70);
}
}   // namespace f4m_142abe7c0

// @f4 0x142abe7f0
namespace f4m_142abe7f0 {
extern char DAT_1438cd028;
void FUN_141b10910(void *object);

void FUN_142abe7f0() { FUN_141b10910(&DAT_1438cd028); }
}   // namespace f4m_142abe7f0

// @f4 0x142abe800
namespace f4m_142abe800 {
void FUN_142936bcc(void (*)());
void FUN_142becbd0();

void FUN_142abe800()
{
    FUN_142936bcc(FUN_142becbd0);
}
}   // namespace f4m_142abe800

// @f4 0x142abe810
namespace f4m_142abe810 {
void FUN_142936bcc(void (*)());
void FUN_142becbe0();

void FUN_142abe810()
{
    FUN_142936bcc(FUN_142becbe0);
}
}   // namespace f4m_142abe810

// @f4 0x142abe820
namespace f4m_142abe820 {
void FUN_142936bcc(void (*)());
void FUN_142becbf0();

void FUN_142abe820()
{
    FUN_142936bcc(FUN_142becbf0);
}
}   // namespace f4m_142abe820

// @f4 0x142abe830
namespace f4m_142abe830 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t DAT_145a5ccf4;

extern "C" uint32_t FUN_142abe830()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a5ccf4 = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142abe830

// @f4 0x142abe850
namespace f4m_142abe850 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t DAT_145ad85a4;

extern "C" uint32_t FUN_142abe850()
{
    uint32_t value = DAT_145a594e0;
    DAT_145ad85a4 = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142abe850

// @f4 0x142abe870
namespace f4m_142abe870 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeCheckUnreachableTarget {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeCheckUnreachableTarget DAT_145ad9ac0;
// vtable of CombatBehaviorTreeCheckUnreachableTarget (src: RTTI)
extern const void* const DAT_142d71cb0[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142becc00();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "CheckUnreachableTarget": dynamic initializer of the global CombatBehaviorTreeCheckUnreachableTarget
void InitCombatBehaviorTreeCheckUnreachableTarget()
{
    FUN_1410c9500(&DAT_145ad9ac0, "CheckUnreachableTarget");
    DAT_145ad9ac0.vtable = DAT_142d71cb0;
    FUN_142936bcc(DAT_142becc00);
}
}   // namespace f4m_142abe870

// @f4 0x142abe8b0
namespace f4m_142abe8b0 {
extern float DAT_145ad9aa8;
extern float DAT_145ad9ab4;

// Derives one global setting from another at startup.
void FUN_142abe8b0()
{
    DAT_145ad9ab4 = DAT_145ad9aa8 * 15.0f;
}
}   // namespace f4m_142abe8b0

// @f4 0x142abe8d0
namespace f4m_142abe8d0 {
extern float DAT_1437dff14;
extern float DAT_145ad9aa8;

void FUN_142abe8d0()
{
    DAT_145ad9aa8 = DAT_1437dff14;
}
}   // namespace f4m_142abe8d0

// @f4 0x142abe8f0
namespace f4m_142abe8f0 {
extern unsigned char DAT_145ad9aa0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abe8f0()
{
	FUN_1414a5bf0(DAT_145ad9aa0, 0);
}
}   // namespace f4m_142abe8f0

// @f4 0x142abe900
namespace f4m_142abe900 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFindValidLocation {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeFindValidLocation DAT_145ad9b20;
// vtable of CombatBehaviorTreeFindValidLocation (src: RTTI)
extern const void* const DAT_142d72198[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142becc10();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "FindValidLocation": dynamic initializer of the global CombatBehaviorTreeFindValidLocation
void InitCombatBehaviorTreeFindValidLocation()
{
    FUN_1410c9500(&DAT_145ad9b20, "FindValidLocation");
    DAT_145ad9b20.vtable = DAT_142d72198;
    FUN_142936bcc(DAT_142becc10);
}
}   // namespace f4m_142abe900

// @f4 0x142abe940
namespace f4m_142abe940 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeReturnToCombatArea {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeReturnToCombatArea DAT_145ad9ad8;
// vtable of CombatBehaviorTreeReturnToCombatArea (src: RTTI)
extern const void* const DAT_142d71d70[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142becc20();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "ReturnToCombatArea": dynamic initializer of the global CombatBehaviorTreeReturnToCombatArea
void InitCombatBehaviorTreeReturnToCombatArea()
{
    FUN_1410c9500(&DAT_145ad9ad8, "ReturnToCombatArea");
    DAT_145ad9ad8.vtable = DAT_142d71d70;
    FUN_142936bcc(DAT_142becc20);
}
}   // namespace f4m_142abe940

// @f4 0x142abe980
namespace f4m_142abe980 {
struct StaticSlot {
    void* vtable;
};

int FUN_14117d020();
void FUN_141173950(StaticSlot* slot, int value);
void FUN_1411737d0(StaticSlot* slot, int value);
void FUN_141172ff0(StaticSlot* slot);
int FUN_142936bcc(void (*callback)());
void FUN_142becc30();

extern StaticSlot DAT_145ad9b38;
extern StaticSlot DAT_145ad9b40;
extern StaticSlot DAT_145ad9b48;
extern StaticSlot DAT_145ad9b50;
extern StaticSlot DAT_145ad9b58;
extern StaticSlot DAT_145ad9b60;
extern char DAT_142d72580;
extern char DAT_142d725a0;
extern char DAT_142d725b8;
extern char DAT_142d725d8;
extern char DAT_142d725f8;
extern char DAT_142d72618;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void FUN_142abe980() {
    FUN_141173950(&DAT_145ad9b38, FUN_14117d020());
    FUN_1411737d0(&DAT_145ad9b40, FUN_14117d020());
    FUN_141172ff0(&DAT_145ad9b48);
    DAT_145ad9b38.vtable = &DAT_142d72580;
    DAT_145ad9b40.vtable = &DAT_142d725a0;
    DAT_145ad9b48.vtable = &DAT_142d725b8;
    DAT_145ad9b50.vtable = &DAT_142d725d8;
    DAT_145ad9b58.vtable = &DAT_142d725f8;
    DAT_145ad9b60.vtable = &DAT_142d72618;
    FUN_142936bcc(FUN_142becc30);
}
}   // namespace f4m_142abe980

// @f4 0x142abea20
namespace f4m_142abea20 {
struct StaticSlot {
    void* vtable;
};

int FUN_14117d130();
void FUN_141173a10(StaticSlot* slot, int value);
void FUN_141173890(StaticSlot* slot, int value);
void FUN_141173070(StaticSlot* slot);
int FUN_142936bcc(void (*callback)());
void FUN_142becc70();

extern StaticSlot DAT_145ad9af0;
extern StaticSlot DAT_145ad9af8;
extern StaticSlot DAT_145ad9b00;
extern StaticSlot DAT_145ad9b08;
extern StaticSlot DAT_145ad9b10;
extern StaticSlot DAT_145ad9b18;
extern char DAT_142d720e0;
extern char DAT_142d72100;
extern char DAT_142d72118;
extern char DAT_142d72138;
extern char DAT_142d72158;
extern char DAT_142d72178;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void FUN_142abea20() {
    FUN_141173a10(&DAT_145ad9af0, FUN_14117d130());
    FUN_141173890(&DAT_145ad9af8, FUN_14117d130());
    FUN_141173070(&DAT_145ad9b00);
    DAT_145ad9af0.vtable = &DAT_142d720e0;
    DAT_145ad9af8.vtable = &DAT_142d72100;
    DAT_145ad9b00.vtable = &DAT_142d72118;
    DAT_145ad9b08.vtable = &DAT_142d72138;
    DAT_145ad9b10.vtable = &DAT_142d72158;
    DAT_145ad9b18.vtable = &DAT_142d72178;
    FUN_142936bcc(FUN_142becc70);
}
}   // namespace f4m_142abea20

// @f4 0x142abeac0
namespace f4m_142abeac0 {
extern float DAT_1437dff48;
extern float DAT_145ad9abc;

// Derives one global setting from another at startup.
void FUN_142abeac0()
{
    DAT_145ad9abc = 1.0f / DAT_1437dff48;
}
}   // namespace f4m_142abeac0

// @f4 0x142abeae0
namespace f4m_142abeae0 {
extern float DAT_145ad9ab4;
extern float DAT_145ad9ab8;

void FUN_142abeae0()
{
    DAT_145ad9ab8 = DAT_145ad9ab4;
}
}   // namespace f4m_142abeae0

// @f4 0x142abeb00
namespace f4m_142abeb00 {
extern float DAT_145ad9aa8;
extern float DAT_145ad9aac;

void FUN_142abeb00()
{
    DAT_145ad9aac = DAT_145ad9aa8;
}
}   // namespace f4m_142abeb00

// @f4 0x142abeb20
namespace f4m_142abeb20 {
extern float DAT_145ad9aa8;
extern float DAT_145ad9ab0;

void FUN_142abeb20()
{
    DAT_145ad9ab0 = DAT_145ad9aa8;
}
}   // namespace f4m_142abeb20

// @f4 0x142abeb40
namespace f4m_142abeb40 {
struct GlobalObject;
extern GlobalObject DAT_145ad9b68;
void FUN_141172de0(GlobalObject* object);
void FUN_142beccb0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142abeb40()
{
    FUN_141172de0(&DAT_145ad9b68);
    return FUN_142936bcc(FUN_142beccb0);
}
}   // namespace f4m_142abeb40

// @f4 0x142abeb60
namespace f4m_142abeb60 {
extern float DAT_145ad9abc;
extern float DAT_145ad9b80;
extern float DAT_145ad9b84;
extern float DAT_145ad9b88;

void FUN_142abeb60()
{
	DAT_145ad9b80 = DAT_145ad9abc;
	DAT_145ad9b84 = DAT_145ad9abc;
	DAT_145ad9b88 = DAT_145ad9abc;
}
}   // namespace f4m_142abeb60

// @f4 0x142abeb90
namespace f4m_142abeb90 {
extern float DAT_1437dff48;
extern float DAT_145ad9b70;
extern float DAT_145ad9b74;
extern float DAT_145ad9b78;

void FUN_142abeb90()
{
	DAT_145ad9b70 = DAT_1437dff48;
	DAT_145ad9b74 = DAT_1437dff48;
	DAT_145ad9b78 = DAT_1437dff48;
}
}   // namespace f4m_142abeb90

// @f4 0x142abebc0
namespace f4m_142abebc0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142becd40();
void FUN_142936bcc(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry DAT_1438cd038[];

void FUN_142abebc0()
{
    int count = 0x1fffff;
    Entry* entry = DAT_1438cd038;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    FUN_142936bcc(FUN_142becd40);
}
}   // namespace f4m_142abebc0

// @f4 0x142abebf0
namespace f4m_142abebf0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abebf0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abebf0

// @f4 0x142abec00
namespace f4m_142abec00 {
void FUN_142936bcc(void (*)());
void FUN_142becda0();

void FUN_142abec00()
{
    FUN_142936bcc(FUN_142becda0);
}
}   // namespace f4m_142abec00

// @f4 0x142abec10
namespace f4m_142abec10 {
void FUN_142936bcc(void (*)());
void FUN_142becdb0();

void FUN_142abec10()
{
    FUN_142936bcc(FUN_142becdb0);
}
}   // namespace f4m_142abec10

// @f4 0x142abec20
namespace f4m_142abec20 {
void FUN_142936bcc(void (*)());
void FUN_142becdc0();

void FUN_142abec20()
{
    FUN_142936bcc(FUN_142becdc0);
}
}   // namespace f4m_142abec20

// @f4 0x142abec30
namespace f4m_142abec30 {
void FUN_142936bcc(void (*)());
void FUN_142becdd0();

void FUN_142abec30()
{
    FUN_142936bcc(FUN_142becdd0);
}
}   // namespace f4m_142abec30

// @f4 0x142abec40
namespace f4m_142abec40 {
class BSFixedString;

extern BSFixedString DAT_145ad9ca8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142becde0();

// src: The initializer's string literal supplies the name.
void InitializeMovementFixedString()
{
    FUN_141b41d40(&DAT_145ad9ca8, "Movement");
    FUN_142936bcc(FUN_142becde0);
}
}   // namespace f4m_142abec40

// @f4 0x142abec70
namespace f4m_142abec70 {
extern char DAT_142d738d8;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad9cb0;
extern char DAT_142d0ce28;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142becdf0();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142abec70() {
    FUN_141001360(&DAT_145ad9cb0, &DAT_142d738d8);
    DAT_145ad9cb0.vtable = &DAT_142d0ce28;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad9cb0);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142becdf0);
}
}   // namespace f4m_142abec70

// @f4 0x142abecf0
namespace f4m_142abecf0 {
extern float DAT_145ad9c88;
extern float DAT_145ad9c94;

// Derives one global setting from another at startup.
void FUN_142abecf0()
{
    DAT_145ad9c94 = DAT_145ad9c88 * 15.0f;
}
}   // namespace f4m_142abecf0

// @f4 0x142abed10
namespace f4m_142abed10 {
extern float DAT_1437e461c;
extern float DAT_145ad9c88;

void FUN_142abed10()
{
    DAT_145ad9c88 = DAT_1437e461c;
}
}   // namespace f4m_142abed10

// @f4 0x142abed30
namespace f4m_142abed30 {
extern char DAT_145ad9c80;
void FUN_1414a5bf0(void *object, int value);

void FUN_142abed30() { FUN_1414a5bf0(&DAT_145ad9c80, 0); }
}   // namespace f4m_142abed30

// @f4 0x142abed40
namespace f4m_142abed40 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMovement {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeMovement DAT_145ad9cc0;
// vtable of CombatBehaviorTreeMovement (src: RTTI)
extern const void* const DAT_142d73920[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142bece00();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "Movement": dynamic initializer of the global CombatBehaviorTreeMovement
void InitCombatBehaviorTreeMovement()
{
    FUN_1410c9500(&DAT_145ad9cc0, "Movement");
    DAT_145ad9cc0.vtable = DAT_142d73920;
    FUN_142936bcc(DAT_142bece00);
}
}   // namespace f4m_142abed40

// @f4 0x142abed80
namespace f4m_142abed80 {
extern float DAT_1437e4650;
extern float DAT_145ad9c9c;

// Derives one global setting from another at startup.
void FUN_142abed80()
{
    DAT_145ad9c9c = 1.0f / DAT_1437e4650;
}
}   // namespace f4m_142abed80

// @f4 0x142abeda0
namespace f4m_142abeda0 {
extern float DAT_145ad9c94;
extern float DAT_145ad9c98;

void FUN_142abeda0()
{
    DAT_145ad9c98 = DAT_145ad9c94;
}
}   // namespace f4m_142abeda0

// @f4 0x142abedc0
namespace f4m_142abedc0 {
extern float DAT_145ad9c94;
extern float DAT_145ad9ca0;

void FUN_142abedc0()
{
    DAT_145ad9ca0 = DAT_145ad9c94;
}
}   // namespace f4m_142abedc0

// @f4 0x142abede0
namespace f4m_142abede0 {
extern float DAT_145ad9c88;
extern float DAT_145ad9c8c;

void FUN_142abede0()
{
    DAT_145ad9c8c = DAT_145ad9c88;
}
}   // namespace f4m_142abede0

// @f4 0x142abee00
namespace f4m_142abee00 {
extern float DAT_145ad9c88;
extern float DAT_145ad9c90;

void FUN_142abee00()
{
    DAT_145ad9c90 = DAT_145ad9c88;
}
}   // namespace f4m_142abee00

// @f4 0x142abee20
namespace f4m_142abee20 {
extern float DAT_145ad9c9c;
extern float DAT_145ad9cf0;
extern float DAT_145ad9cf4;
extern float DAT_145ad9cf8;

void FUN_142abee20()
{
	DAT_145ad9cf0 = DAT_145ad9c9c;
	DAT_145ad9cf4 = DAT_145ad9c9c;
	DAT_145ad9cf8 = DAT_145ad9c9c;
}
}   // namespace f4m_142abee20

// @f4 0x142abee50
namespace f4m_142abee50 {
extern float DAT_1437e4650;
extern float DAT_145ad9ce0;
extern float DAT_145ad9ce4;
extern float DAT_145ad9ce8;

void FUN_142abee50()
{
	DAT_145ad9ce0 = DAT_1437e4650;
	DAT_145ad9ce4 = DAT_1437e4650;
	DAT_145ad9ce8 = DAT_1437e4650;
}
}   // namespace f4m_142abee50

// @f4 0x142abee80
namespace f4m_142abee80 {
extern unsigned char DAT_1438cd038[];
void FUN_142bece60();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abee80() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bece60);
}
}   // namespace f4m_142abee80

// @f4 0x142abeeb0
namespace f4m_142abeeb0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abeeb0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abeeb0

// @f4 0x142abeec0
namespace f4m_142abeec0 {
void FUN_142936bcc(void (*)());
void FUN_142becec0();

void FUN_142abeec0()
{
    FUN_142936bcc(FUN_142becec0);
}
}   // namespace f4m_142abeec0

// @f4 0x142abeed0
namespace f4m_142abeed0 {
void FUN_142936bcc(void (*)());
void FUN_142beced0();

void FUN_142abeed0()
{
    FUN_142936bcc(FUN_142beced0);
}
}   // namespace f4m_142abeed0

// @f4 0x142abeee0
namespace f4m_142abeee0 {
void FUN_142936bcc(void (*)());
void FUN_142becee0();

void FUN_142abeee0()
{
    FUN_142936bcc(FUN_142becee0);
}
}   // namespace f4m_142abeee0

// @f4 0x142abeef0
namespace f4m_142abeef0 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeBow {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeBow DAT_145ad9d60;
// vtable of CombatBehaviorTreeBow (src: RTTI)
extern const void* const DAT_142d73fd0[];
// tree name "Bow"
extern const char DAT_142c6be74[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142becef0();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "Bow": dynamic initializer of the global CombatBehaviorTreeBow
void InitCombatBehaviorTreeBow()
{
    FUN_1410c9500(&DAT_145ad9d60, DAT_142c6be74);
    DAT_145ad9d60.vtable = DAT_142d73fd0;
    FUN_142936bcc(DAT_142becef0);
}
}   // namespace f4m_142abeef0

// @f4 0x142abef30
namespace f4m_142abef30 {
extern float DAT_145ad9d48;
extern float DAT_145ad9d54;

// Derives one global setting from another at startup.
void FUN_142abef30()
{
    DAT_145ad9d54 = DAT_145ad9d48 * 15.0f;
}
}   // namespace f4m_142abef30

// @f4 0x142abef50
namespace f4m_142abef50 {
extern float DAT_1437e4ec8;
extern float DAT_145ad9d48;

void FUN_142abef50()
{
    DAT_145ad9d48 = DAT_1437e4ec8;
}
}   // namespace f4m_142abef50

// @f4 0x142abef70
namespace f4m_142abef70 {
extern unsigned char DAT_145ad9d40[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abef70()
{
	FUN_1414a5bf0(DAT_145ad9d40, 0);
}
}   // namespace f4m_142abef70

// @f4 0x142abef80
namespace f4m_142abef80 {
extern float DAT_1437e4efc;
extern float DAT_145ad9d5c;

// Derives one global setting from another at startup.
void FUN_142abef80()
{
    DAT_145ad9d5c = 1.0f / DAT_1437e4efc;
}
}   // namespace f4m_142abef80

// @f4 0x142abefa0
namespace f4m_142abefa0 {
extern float DAT_145ad9d54;
extern float DAT_145ad9d58;

void FUN_142abefa0()
{
    DAT_145ad9d58 = DAT_145ad9d54;
}
}   // namespace f4m_142abefa0

// @f4 0x142abefc0
namespace f4m_142abefc0 {
extern float DAT_145ad9d48;
extern float DAT_145ad9d4c;

void FUN_142abefc0()
{
    DAT_145ad9d4c = DAT_145ad9d48;
}
}   // namespace f4m_142abefc0

// @f4 0x142abefe0
namespace f4m_142abefe0 {
extern float DAT_145ad9d48;
extern float DAT_145ad9d50;

void FUN_142abefe0()
{
    DAT_145ad9d50 = DAT_145ad9d48;
}
}   // namespace f4m_142abefe0

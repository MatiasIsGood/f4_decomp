// src/f4staging/f4blk_142ab0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142abf000
namespace f4m_142abf000 {
extern float DAT_145ad9d5c;
extern float DAT_145ad9d90;
extern float DAT_145ad9d94;
extern float DAT_145ad9d98;

void FUN_142abf000()
{
	DAT_145ad9d90 = DAT_145ad9d5c;
	DAT_145ad9d94 = DAT_145ad9d5c;
	DAT_145ad9d98 = DAT_145ad9d5c;
}
}   // namespace f4m_142abf000

// @f4 0x142abf030
namespace f4m_142abf030 {
extern float DAT_1437e4efc;
extern float DAT_145ad9d80;
extern float DAT_145ad9d84;
extern float DAT_145ad9d88;

void FUN_142abf030()
{
	DAT_145ad9d80 = DAT_1437e4efc;
	DAT_145ad9d84 = DAT_1437e4efc;
	DAT_145ad9d88 = DAT_1437e4efc;
}
}   // namespace f4m_142abf030

// @f4 0x142abf060
namespace f4m_142abf060 {
extern unsigned char DAT_1438cd038[];
void FUN_142becf70();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abf060() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142becf70);
}
}   // namespace f4m_142abf060

// @f4 0x142abf090
namespace f4m_142abf090 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abf090()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abf090

// @f4 0x142abf0a0
namespace f4m_142abf0a0 {
void FUN_142936bcc(void (*)());
void FUN_142becfd0();

void FUN_142abf0a0()
{
    FUN_142936bcc(FUN_142becfd0);
}
}   // namespace f4m_142abf0a0

// @f4 0x142abf0b0
namespace f4m_142abf0b0 {
void FUN_142936bcc(void (*)());
void FUN_142becfe0();

void FUN_142abf0b0()
{
    FUN_142936bcc(FUN_142becfe0);
}
}   // namespace f4m_142abf0b0

// @f4 0x142abf0c0
namespace f4m_142abf0c0 {
void FUN_142936bcc(void (*)());
void FUN_142becff0();

void FUN_142abf0c0()
{
    FUN_142936bcc(FUN_142becff0);
}
}   // namespace f4m_142abf0c0

// @f4 0x142abf0d0
namespace f4m_142abf0d0 {
extern void* DAT_145ad9e38;
extern uint32_t DAT_145ad9e48;
extern unsigned char DAT_142d74508[];

void FUN_141001360(void* member, const char* name);
void FUN_142bed000();
void FUN_142936bcc(void (*destroy)());

struct SingletonArray_141195790
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase members;
    uint32_t alignment;
    uint32_t storageSize;
};

SingletonArray_141195790* GetSingletonArray_141195790();

static inline void RegisterBlackboardMember(SingletonArray_141195790* owner, void** timer,
                                             uint32_t& offset)
{
    const uint32_t needed = owner->storageSize + 8;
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

// src: PC_PDB_2019 0x142abf0d0
void InitCrouchRestrictionTimer()
{
    void** timer = &DAT_145ad9e38;
    FUN_141001360(timer, "CrouchRestrictionTimer");
    DAT_145ad9e48 = 0;
    DAT_145ad9e38 = DAT_142d74508;

    RegisterBlackboardMember(GetSingletonArray_141195790(), timer, DAT_145ad9e48);
    FUN_142936bcc(FUN_142bed000);
}
}   // namespace f4m_142abf0d0

// @f4 0x142abf1a0
namespace f4m_142abf1a0 {
extern float DAT_145ad9de8;
extern float DAT_145ad9df4;

// Derives one global setting from another at startup.
void FUN_142abf1a0()
{
    DAT_145ad9df4 = DAT_145ad9de8 * 15.0f;
}
}   // namespace f4m_142abf1a0

// @f4 0x142abf1c0
namespace f4m_142abf1c0 {
extern float DAT_145ad9de8;
extern float DAT_145ad9e34;

// Derives one global setting from another at startup.
void FUN_142abf1c0()
{
    DAT_145ad9e34 = DAT_145ad9de8 * 180.0f;
}
}   // namespace f4m_142abf1c0

// @f4 0x142abf1e0
namespace f4m_142abf1e0 {
extern float DAT_1437e512c;
extern float DAT_145ad9de8;

void FUN_142abf1e0()
{
    DAT_145ad9de8 = DAT_1437e512c;
}
}   // namespace f4m_142abf1e0

// @f4 0x142abf200
namespace f4m_142abf200 {
extern float DAT_145ad9de8;
extern float DAT_145ad9e6c;

// Derives one global setting from another at startup.
void FUN_142abf200()
{
    DAT_145ad9e6c = DAT_145ad9de8 * 360.0f;
}
}   // namespace f4m_142abf200

// @f4 0x142abf220
namespace f4m_142abf220 {
extern float DAT_145ad9de8;
extern float DAT_145ad9e30;

// Derives one global setting from another at startup.
void FUN_142abf220()
{
    DAT_145ad9e30 = DAT_145ad9de8 * 60.0f;
}
}   // namespace f4m_142abf220

// @f4 0x142abf240
namespace f4m_142abf240 {
extern float DAT_145ad9de8;
extern float DAT_145ad9e68;

// Derives one global setting from another at startup.
void FUN_142abf240()
{
    DAT_145ad9e68 = DAT_145ad9de8 * 90.0f;
}
}   // namespace f4m_142abf240

// @f4 0x142abf260
namespace f4m_142abf260 {
extern unsigned char DAT_145ad9de0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abf260()
{
	FUN_1414a5bf0(DAT_145ad9de0, 0);
}
}   // namespace f4m_142abf260

// @f4 0x142abf270
namespace f4m_142abf270 {
extern void* DAT_145ad9e50;
extern uint32_t DAT_145ad9e60;
extern unsigned char DAT_142d74508[];

void FUN_141001360(void* member, const char* name);
void FUN_142bed010();
void FUN_142936bcc(void (*destroy)());

struct OptimalRangeBlackboardMembers
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase members;
    uint32_t alignment;
    uint32_t storageSize;
};

OptimalRangeBlackboardMembers* FUN_141195790();

static inline void RegisterOptimalRangeTimer(OptimalRangeBlackboardMembers* owner,
                                              void** timer, uint32_t& offset)
{
    const uint32_t needed = owner->storageSize + 8;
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

// src: PC_PDB_2019 0x142abf270
void InitMaintainOptimalRangeRestrictionTimer()
{
    void** timer = &DAT_145ad9e50;
    FUN_141001360(timer, "MaintainOptimalRangeRestrictionTimer");
    DAT_145ad9e60 = 0;
    DAT_145ad9e50 = DAT_142d74508;

    RegisterOptimalRangeTimer(FUN_141195790(), timer, DAT_145ad9e60);
    FUN_142936bcc(FUN_142bed010);
}
}   // namespace f4m_142abf270

// @f4 0x142abf340
namespace f4m_142abf340 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeRangedMovement {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeRangedMovement DAT_145ad9e00;
// vtable of CombatBehaviorTreeRangedMovement (src: RTTI)
extern const void* const DAT_142d74320[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142bed020();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "RangedMovement": dynamic initializer of the global CombatBehaviorTreeRangedMovement
void InitCombatBehaviorTreeRangedMovement()
{
    FUN_1410c9500(&DAT_145ad9e00, "RangedMovement");
    DAT_145ad9e00.vtable = DAT_142d74320;
    FUN_142936bcc(DAT_142bed020);
}
}   // namespace f4m_142abf340

// @f4 0x142abf380
namespace f4m_142abf380 {
extern void* DAT_145ad9e18;
extern uint32_t DAT_145ad9e28;
extern unsigned char DAT_142d74508[];

void FUN_141001360(void* member, const char* name);
void FUN_142bed030();
void FUN_142936bcc(void (*destroy)());

struct SingletonArray_141195790
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase members;
    uint32_t alignment;
    uint32_t storageSize;
};

SingletonArray_141195790* GetSingletonArray_141195790();

static inline void RegisterStrafeTimer(SingletonArray_141195790* owner, void** timer,
                                      uint32_t& offset)
{
    const uint32_t needed = owner->storageSize + 8;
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

// src: PC_PDB_2019 0x142abf380
void InitStrafeRestrictionTimer()
{
    void** timer = &DAT_145ad9e18;
    FUN_141001360(timer, "StrafeRestrictionTimer");
    DAT_145ad9e28 = 0;
    DAT_145ad9e18 = DAT_142d74508;

    RegisterStrafeTimer(GetSingletonArray_141195790(), timer, DAT_145ad9e28);
    FUN_142936bcc(FUN_142bed030);
}
}   // namespace f4m_142abf380

// @f4 0x142abf450
namespace f4m_142abf450 {
extern float DAT_1437e5160;
extern float DAT_145ad9dfc;

// Derives one global setting from another at startup.
void FUN_142abf450()
{
    DAT_145ad9dfc = 1.0f / DAT_1437e5160;
}
}   // namespace f4m_142abf450

// @f4 0x142abf470
namespace f4m_142abf470 {
extern float DAT_145ad9df4;
extern float DAT_145ad9df8;

void FUN_142abf470()
{
    DAT_145ad9df8 = DAT_145ad9df4;
}
}   // namespace f4m_142abf470

// @f4 0x142abf490
namespace f4m_142abf490 {
extern float DAT_145ad9de8;
extern float DAT_145ad9dec;

void FUN_142abf490()
{
    DAT_145ad9dec = DAT_145ad9de8;
}
}   // namespace f4m_142abf490

// @f4 0x142abf4b0
namespace f4m_142abf4b0 {
extern float DAT_145ad9de8;
extern float DAT_145ad9df0;

void FUN_142abf4b0()
{
    DAT_145ad9df0 = DAT_145ad9de8;
}
}   // namespace f4m_142abf4b0

// @f4 0x142abf4d0
namespace f4m_142abf4d0 {
extern float DAT_145ad9dfc;
extern float DAT_145ad9e80;
extern float DAT_145ad9e84;
extern float DAT_145ad9e88;

void FUN_142abf4d0()
{
	DAT_145ad9e80 = DAT_145ad9dfc;
	DAT_145ad9e84 = DAT_145ad9dfc;
	DAT_145ad9e88 = DAT_145ad9dfc;
}
}   // namespace f4m_142abf4d0

// @f4 0x142abf500
namespace f4m_142abf500 {
struct AxisValues
{
    float x;
    float y;
    float z;
};

extern float DAT_1437e5160;
extern AxisValues DAT_145ad9e70;

void FUN_142abf500()
{
    const float value = DAT_1437e5160;
    DAT_145ad9e70.x = value;
    DAT_145ad9e70.y = value;
    DAT_145ad9e70.z = value;
}
}   // namespace f4m_142abf500

// @f4 0x142abf530
namespace f4m_142abf530 {
extern unsigned char DAT_1438cd038[];
void FUN_142bed140();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abf530() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bed140);
}
}   // namespace f4m_142abf530

// @f4 0x142abf560
namespace f4m_142abf560 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abf560()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abf560

// @f4 0x142abf570
namespace f4m_142abf570 {
void FUN_142936bcc(void (*)());
void FUN_142bed1a0();

void FUN_142abf570()
{
    FUN_142936bcc(FUN_142bed1a0);
}
}   // namespace f4m_142abf570

// @f4 0x142abf580
namespace f4m_142abf580 {
void FUN_142936bcc(void (*)());
void FUN_142bed1b0();

void FUN_142abf580()
{
    FUN_142936bcc(FUN_142bed1b0);
}
}   // namespace f4m_142abf580

// @f4 0x142abf590
namespace f4m_142abf590 {
void FUN_142936bcc(void (*)());
void FUN_142bed1c0();

void FUN_142abf590()
{
    FUN_142936bcc(FUN_142bed1c0);
}
}   // namespace f4m_142abf590

// @f4 0x142abf5a0
namespace f4m_142abf5a0 {
void FUN_142936bcc(void (*)());
void FUN_142bed1d0();

void FUN_142abf5a0()
{
    FUN_142936bcc(FUN_142bed1d0);
}
}   // namespace f4m_142abf5a0

// @f4 0x142abf5b0
namespace f4m_142abf5b0 {
extern float DAT_145ad9f48;
extern float DAT_145ad9f54;

// Derives one global setting from another at startup.
void FUN_142abf5b0()
{
    DAT_145ad9f54 = DAT_145ad9f48 * 15.0f;
}
}   // namespace f4m_142abf5b0

// @f4 0x142abf5d0
namespace f4m_142abf5d0 {
extern float DAT_145ad9f48;
extern float DAT_145ada014;

// Derives one global setting from another at startup.
void FUN_142abf5d0()
{
    DAT_145ada014 = DAT_145ad9f48 * 180.0f;
}
}   // namespace f4m_142abf5d0

// @f4 0x142abf5f0
namespace f4m_142abf5f0 {
extern float DAT_1437e5c5c;
extern float DAT_145ad9f48;

void FUN_142abf5f0()
{
    DAT_145ad9f48 = DAT_1437e5c5c;
}
}   // namespace f4m_142abf5f0

// @f4 0x142abf610
namespace f4m_142abf610 {
extern float DAT_145ad9f48;
extern float DAT_145ada010;

// Derives one global setting from another at startup.
void FUN_142abf610()
{
    DAT_145ada010 = DAT_145ad9f48 * 360.0f;
}
}   // namespace f4m_142abf610

// @f4 0x142abf630
namespace f4m_142abf630 {
extern unsigned char DAT_145ad9f40[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abf630()
{
	FUN_1414a5bf0(DAT_145ad9f40, 0);
}
}   // namespace f4m_142abf630

// @f4 0x142abf640
namespace f4m_142abf640 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeSearch {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeSearch DAT_145ad9f60;
// vtable of CombatBehaviorTreeSearch (src: RTTI)
extern const void* const DAT_142d74e18[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142bed1e0();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "Search": dynamic initializer of the global CombatBehaviorTreeSearch
void InitCombatBehaviorTreeSearch()
{
    FUN_1410c9500(&DAT_145ad9f60, "Search");
    DAT_145ad9f60.vtable = DAT_142d74e18;
    FUN_142936bcc(DAT_142bed1e0);
}
}   // namespace f4m_142abf640

// @f4 0x142abf680
namespace f4m_142abf680 {
extern "C" int FUN_1411af640();
extern "C" void FUN_1411a12e0(void *obj, int typeId);
extern "C" void FUN_1411a10a0(void *obj, int typeId);
extern "C" void FUN_1411a0520(void *obj);
extern "C" void FUN_142936bcc(void *obj);

extern "C" void *DAT_145ad9fe0;
extern "C" void *DAT_145ad9fe8;
extern "C" void *DAT_145ad9ff0;
extern "C" void *DAT_145ad9ff8;
extern "C" void *DAT_145ada000;
extern "C" void *DAT_145ada008;

extern "C" char DAT_142d75bc8;
extern "C" char DAT_142d75be8;
extern "C" char DAT_142d75c00;
extern "C" char DAT_142d75c20;
extern "C" char DAT_142d75c40;
extern "C" char DAT_142d75c60;
extern "C" char DAT_142bed1f0;

// src: reasoned name - static initializer that registers the investigate-location combat pathing request types.
void InitInvestigateLocationPathingRegistrations()
{
    FUN_1411a12e0(&DAT_145ad9fe0, FUN_1411af640());
    FUN_1411a10a0(&DAT_145ad9fe8, FUN_1411af640());
    FUN_1411a0520(&DAT_145ad9ff0);

    DAT_145ad9fe0 = &DAT_142d75bc8;
    DAT_145ad9fe8 = &DAT_142d75be8;
    DAT_145ad9ff0 = &DAT_142d75c00;
    DAT_145ad9ff8 = &DAT_142d75c20;
    DAT_145ada000 = &DAT_142d75c40;
    DAT_145ada008 = &DAT_142d75c60;

    FUN_142936bcc(&DAT_142bed1f0);
}
}   // namespace f4m_142abf680

// @f4 0x142abf720
namespace f4m_142abf720 {
struct StaticSlot {
    void* vtable;
};

int FUN_1411af750();
void FUN_1411a13a0(StaticSlot* slot, int value);
void FUN_1411a1160(StaticSlot* slot, int value);
void FUN_1411a05a0(StaticSlot* slot);
int FUN_142936bcc(void (*callback)());
void FUN_142bed230();

extern StaticSlot DAT_145ad9f78;
extern StaticSlot DAT_145ad9f80;
extern StaticSlot DAT_145ad9f88;
extern StaticSlot DAT_145ad9f90;
extern StaticSlot DAT_145ad9f98;
extern StaticSlot DAT_145ad9fa0;
extern char DAT_142d75308;
extern char DAT_142d75328;
extern char DAT_142d75340;
extern char DAT_142d75360;
extern char DAT_142d75380;
extern char DAT_142d753a0;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void FUN_142abf720() {
    FUN_1411a13a0(&DAT_145ad9f78, FUN_1411af750());
    FUN_1411a1160(&DAT_145ad9f80, FUN_1411af750());
    FUN_1411a05a0(&DAT_145ad9f88);
    DAT_145ad9f78.vtable = &DAT_142d75308;
    DAT_145ad9f80.vtable = &DAT_142d75328;
    DAT_145ad9f88.vtable = &DAT_142d75340;
    DAT_145ad9f90.vtable = &DAT_142d75360;
    DAT_145ad9f98.vtable = &DAT_142d75380;
    DAT_145ad9fa0.vtable = &DAT_142d753a0;
    FUN_142936bcc(FUN_142bed230);
}
}   // namespace f4m_142abf720

// @f4 0x142abf7c0
namespace f4m_142abf7c0 {
struct StaticSlot {
    void* vtable;
};

int FUN_1411af860();
void FUN_1411a1460(StaticSlot* slot, int value);
void FUN_1411a1220(StaticSlot* slot, int value);
void FUN_1411a0620(StaticSlot* slot);
int FUN_142936bcc(void (*callback)());
void FUN_142bed270();

extern StaticSlot DAT_145ad9fb0;
extern StaticSlot DAT_145ad9fb8;
extern StaticSlot DAT_145ad9fc0;
extern StaticSlot DAT_145ad9fc8;
extern StaticSlot DAT_145ad9fd0;
extern StaticSlot DAT_145ad9fd8;
extern char DAT_142d757c8;
extern char DAT_142d757e8;
extern char DAT_142d75800;
extern char DAT_142d75820;
extern char DAT_142d75840;
extern char DAT_142d75860;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void FUN_142abf7c0() {
    FUN_1411a1460(&DAT_145ad9fb0, FUN_1411af860());
    FUN_1411a1220(&DAT_145ad9fb8, FUN_1411af860());
    FUN_1411a0620(&DAT_145ad9fc0);
    DAT_145ad9fb0.vtable = &DAT_142d757c8;
    DAT_145ad9fb8.vtable = &DAT_142d757e8;
    DAT_145ad9fc0.vtable = &DAT_142d75800;
    DAT_145ad9fc8.vtable = &DAT_142d75820;
    DAT_145ad9fd0.vtable = &DAT_142d75840;
    DAT_145ad9fd8.vtable = &DAT_142d75860;
    FUN_142936bcc(FUN_142bed270);
}
}   // namespace f4m_142abf7c0

// @f4 0x142abf860
namespace f4m_142abf860 {
extern float DAT_1437e5c90;
extern float DAT_145ad9f5c;

// Derives one global setting from another at startup.
void FUN_142abf860()
{
    DAT_145ad9f5c = 1.0f / DAT_1437e5c90;
}
}   // namespace f4m_142abf860

// @f4 0x142abf880
namespace f4m_142abf880 {
extern float DAT_145ad9f54;
extern float DAT_145ad9f58;

void FUN_142abf880()
{
    DAT_145ad9f58 = DAT_145ad9f54;
}
}   // namespace f4m_142abf880

// @f4 0x142abf8a0
namespace f4m_142abf8a0 {
extern float DAT_145ad9f48;
extern float DAT_145ad9f4c;

void FUN_142abf8a0()
{
    DAT_145ad9f4c = DAT_145ad9f48;
}
}   // namespace f4m_142abf8a0

// @f4 0x142abf8c0
namespace f4m_142abf8c0 {
extern float DAT_145ad9f48;
extern float DAT_145ad9f50;

void FUN_142abf8c0()
{
    DAT_145ad9f50 = DAT_145ad9f48;
}
}   // namespace f4m_142abf8c0

// @f4 0x142abf8e0
namespace f4m_142abf8e0 {
namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint32_t value, uint32_t seed);
}

struct NoOpPreviousValueFunctor {
    uint8_t dummy;
};

struct BSTScatterTable {
    uint8_t pad[0x618];
    void* entries;
};

struct BSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
extern uint32_t DAT_145ada054;
extern uint32_t DAT_145ada050;
extern void* DAT_145ad9fa8;
extern const void* DAT_142d75448;
extern const void* DAT_142d75468;
void FUN_142bed310();
int atexit(void (*func)(void));
uint32_t FUN_141b10470(uint32_t& outCrc, const char* str, int caseMode, uint32_t seed);
BSTFactoryManager& FUN_14077afb0();
bool FUN_14077a5c0(BSTScatterTable* table, void* entries, uint32_t hash, const uint32_t& key, void* const& value, NoOpPreviousValueFunctor& functor);
void FUN_14077b100(BSTScatterTable* table);
}

static inline uint32_t HashUInt32(uint32_t val) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, val, 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const uint32_t& key, void* const& value) {
    uint32_t hash = HashUInt32(key);
    NoOpPreviousValueFunctor functor;
    while (!FUN_14077a5c0(table, table->entries, hash, key, value, functor)) {
        FUN_14077b100(table);
    }
}

// Dynamic initializer for AutoRegisterCreator<CombatSearchLockData>.
// src: PC_PDB_2019 0x142abf8e0
int InitCombatSearchLockDataCreator_142abf8e0() {
    {
        uint32_t key;
        if ((DAT_145ada054 & 1) == 0) {
            DAT_145ada054 |= 1;
            uint32_t crc = 0;
            FUN_141b10470(crc, "CombatSearchLockData", 0, 0);
            DAT_145ada050 = crc;
            key = crc;
        } else {
            key = DAT_145ada050;
        }
        DAT_145ad9fa8 = const_cast<void*>(static_cast<const void*>(&DAT_142d75448));
        void* creator = &DAT_145ad9fa8;
        BSTFactoryManager& mgr = FUN_14077afb0();
        InsertEntry(&mgr.table, key, creator);
        DAT_145ad9fa8 = const_cast<void*>(static_cast<const void*>(&DAT_142d75468));
    }
    return atexit(FUN_142bed310);
}
}   // namespace f4m_142abf8e0

// @f4 0x142abf9f0
namespace f4m_142abf9f0 {
extern float DAT_145ad9f5c;
extern float DAT_145ada030;
extern float DAT_145ada034;
extern float DAT_145ada038;

void FUN_142abf9f0()
{
	DAT_145ada030 = DAT_145ad9f5c;
	DAT_145ada034 = DAT_145ad9f5c;
	DAT_145ada038 = DAT_145ad9f5c;
}
}   // namespace f4m_142abf9f0

// @f4 0x142abfa20
namespace f4m_142abfa20 {
extern float DAT_1437e5c90;
extern float DAT_145ada020;
extern float DAT_145ada024;
extern float DAT_145ada028;

void FUN_142abfa20()
{
	DAT_145ada020 = DAT_1437e5c90;
	DAT_145ada024 = DAT_1437e5c90;
	DAT_145ada028 = DAT_1437e5c90;
}
}   // namespace f4m_142abfa20

// @f4 0x142abfa50
namespace f4m_142abfa50 {
extern unsigned char DAT_1438cd038[];
void FUN_142bed3e0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abfa50() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bed3e0);
}
}   // namespace f4m_142abfa50

// @f4 0x142abfa80
namespace f4m_142abfa80 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abfa80()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abfa80

// @f4 0x142abfa90
namespace f4m_142abfa90 {
void FUN_142936bcc(void (*)());
void FUN_142bed440();

void FUN_142abfa90()
{
    FUN_142936bcc(FUN_142bed440);
}
}   // namespace f4m_142abfa90

// @f4 0x142abfaa0
namespace f4m_142abfaa0 {
void FUN_142936bcc(void (*)());
void FUN_142bed450();

void FUN_142abfaa0()
{
    FUN_142936bcc(FUN_142bed450);
}
}   // namespace f4m_142abfaa0

// @f4 0x142abfab0
namespace f4m_142abfab0 {
void FUN_142936bcc(void (*)());
void FUN_142bed460();

void FUN_142abfab0()
{
    FUN_142936bcc(FUN_142bed460);
}
}   // namespace f4m_142abfab0

// @f4 0x142abfac0
namespace f4m_142abfac0 {
void FUN_142936bcc(void (*)());
void FUN_142bed470();

void FUN_142abfac0()
{
    FUN_142936bcc(FUN_142bed470);
}
}   // namespace f4m_142abfac0

// @f4 0x142abfad0
namespace f4m_142abfad0 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t DAT_145a594e4;

extern "C" uint32_t FUN_142abfad0()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a594e4 = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142abfad0

// @f4 0x142abfaf0
namespace f4m_142abfaf0 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t DAT_145a5cf38;

extern "C" uint32_t FUN_142abfaf0()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a5cf38 = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142abfaf0

// @f4 0x142abfb10
namespace f4m_142abfb10 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t DAT_145a5c970;

extern "C" uint32_t FUN_142abfb10()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a5c970 = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142abfb10

// @f4 0x142abfb30
namespace f4m_142abfb30 {
extern char DAT_142d77810;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ada228;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bed480();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142abfb30() {
    FUN_141001360(&DAT_145ada228, &DAT_142d77810);
    DAT_145ada228.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ada228);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bed480);
}
}   // namespace f4m_142abfb30

// @f4 0x142abfbb0
namespace f4m_142abfbb0 {
extern char DAT_142d777f8;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ada218;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bed490();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142abfbb0() {
    FUN_141001360(&DAT_145ada218, &DAT_142d777f8);
    DAT_145ada218.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ada218);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bed490);
}
}   // namespace f4m_142abfbb0

// @f4 0x142abfc30
namespace f4m_142abfc30 {
extern float DAT_145ada1f8;
extern float DAT_145ada204;

// Derives one global setting from another at startup.
void FUN_142abfc30()
{
    DAT_145ada204 = DAT_145ada1f8 * 15.0f;
}
}   // namespace f4m_142abfc30

// @f4 0x142abfc50
namespace f4m_142abfc50 {
extern float DAT_145ada1f8;
extern float DAT_145ada274;

// Derives one global setting from another at startup.
void FUN_142abfc50()
{
    DAT_145ada274 = DAT_145ada1f8 * 180.0f;
}
}   // namespace f4m_142abfc50

// @f4 0x142abfc70
namespace f4m_142abfc70 {
extern float DAT_1437ec4ac;
extern float DAT_145ada1f8;

void FUN_142abfc70()
{
    DAT_145ada1f8 = DAT_1437ec4ac;
}
}   // namespace f4m_142abfc70

// @f4 0x142abfc90
namespace f4m_142abfc90 {
extern float DAT_145ada1f8;
extern float DAT_145ada214;

// Derives one global setting from another at startup.
void FUN_142abfc90()
{
    DAT_145ada214 = DAT_145ada1f8 * 30.0f;
}
}   // namespace f4m_142abfc90

// @f4 0x142abfcb0
namespace f4m_142abfcb0 {
extern float DAT_145ada1f8;
extern float DAT_145ada270;

// Derives one global setting from another at startup.
void FUN_142abfcb0()
{
    DAT_145ada270 = DAT_145ada1f8 * 90.0f;
}
}   // namespace f4m_142abfcb0

// @f4 0x142abfcd0
namespace f4m_142abfcd0 {
extern unsigned char DAT_145ada1f0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abfcd0()
{
	FUN_1414a5bf0(DAT_145ada1f0, 0);
}
}   // namespace f4m_142abfcd0

// @f4 0x142abfce0
namespace f4m_142abfce0 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorMoveInCover {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorMoveInCover DAT_145ada250;
// vtable of CombatBehaviorMoveInCover (src: RTTI)
extern const void* const DAT_142d77970[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142bed4a0();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "MoveInCover": dynamic initializer of the global CombatBehaviorMoveInCover
void InitCombatBehaviorMoveInCover()
{
    FUN_1410c9500(&DAT_145ada250, "MoveInCover");
    DAT_145ada250.vtable = DAT_142d77970;
    FUN_142936bcc(DAT_142bed4a0);
}
}   // namespace f4m_142abfce0

// @f4 0x142abfd20
namespace f4m_142abfd20 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeUseCover {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeUseCover DAT_145ada238;
// vtable of CombatBehaviorTreeUseCover (src: RTTI)
extern const void* const DAT_142d77838[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);
// destroys the global tree at exit
extern void DAT_142bed4b0();
int FUN_142936bcc(void (*func)());

// src: RTTI + STRING "UseCover": dynamic initializer of the global CombatBehaviorTreeUseCover
void InitCombatBehaviorTreeUseCover()
{
    FUN_1410c9500(&DAT_145ada238, "UseCover");
    DAT_145ada238.vtable = DAT_142d77838;
    FUN_142936bcc(DAT_142bed4b0);
}
}   // namespace f4m_142abfd20

// @f4 0x142abfd60
namespace f4m_142abfd60 {
struct GlobalObject;
extern GlobalObject DAT_145ada2a8;
void FUN_1411c8fa0(GlobalObject* object);
void FUN_142bed4c0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142abfd60()
{
    FUN_1411c8fa0(&DAT_145ada2a8);
    return FUN_142936bcc(FUN_142bed4c0);
}
}   // namespace f4m_142abfd60

// @f4 0x142abfd80
namespace f4m_142abfd80 {
struct StaticSlot {
    void* vtable;
};

int FUN_1411d1f00();
void FUN_1411c97b0(StaticSlot* slot, int value);
void FUN_1411c96f0(StaticSlot* slot, int value);
void FUN_1411c9210(StaticSlot* slot);
int FUN_142936bcc(void (*callback)());
void FUN_142bed4d0();

extern StaticSlot DAT_145ada278;
extern StaticSlot DAT_145ada280;
extern StaticSlot DAT_145ada288;
extern StaticSlot DAT_145ada290;
extern StaticSlot DAT_145ada298;
extern StaticSlot DAT_145ada2a0;
extern char DAT_142d77f30;
extern char DAT_142d77f50;
extern char DAT_142d77f68;
extern char DAT_142d77f88;
extern char DAT_142d77fa8;
extern char DAT_142d77fc8;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void FUN_142abfd80() {
    FUN_1411c97b0(&DAT_145ada278, FUN_1411d1f00());
    FUN_1411c96f0(&DAT_145ada280, FUN_1411d1f00());
    FUN_1411c9210(&DAT_145ada288);
    DAT_145ada278.vtable = &DAT_142d77f30;
    DAT_145ada280.vtable = &DAT_142d77f50;
    DAT_145ada288.vtable = &DAT_142d77f68;
    DAT_145ada290.vtable = &DAT_142d77f88;
    DAT_145ada298.vtable = &DAT_142d77fa8;
    DAT_145ada2a0.vtable = &DAT_142d77fc8;
    FUN_142936bcc(FUN_142bed4d0);
}
}   // namespace f4m_142abfd80

// @f4 0x142abfe20
namespace f4m_142abfe20 {
extern float DAT_1437ec4e0;
extern float DAT_145ada20c;

// Derives one global setting from another at startup.
void FUN_142abfe20()
{
    DAT_145ada20c = 1.0f / DAT_1437ec4e0;
}
}   // namespace f4m_142abfe20

// @f4 0x142abfe40
namespace f4m_142abfe40 {
extern float DAT_145ada204;
extern float DAT_145ada208;

void FUN_142abfe40()
{
    DAT_145ada208 = DAT_145ada204;
}
}   // namespace f4m_142abfe40

// @f4 0x142abfe60
namespace f4m_142abfe60 {
extern float DAT_145ada204;
extern float DAT_145ada210;

void FUN_142abfe60()
{
    DAT_145ada210 = DAT_145ada204;
}
}   // namespace f4m_142abfe60

// @f4 0x142abfe80
namespace f4m_142abfe80 {
extern float DAT_145ada1f8;
extern float DAT_145ada1fc;

void FUN_142abfe80()
{
    DAT_145ada1fc = DAT_145ada1f8;
}
}   // namespace f4m_142abfe80

// @f4 0x142abfea0
namespace f4m_142abfea0 {
extern float DAT_145ada1f8;
extern float DAT_145ada200;

void FUN_142abfea0()
{
    DAT_145ada200 = DAT_145ada1f8;
}
}   // namespace f4m_142abfea0

// @f4 0x142abfec0
namespace f4m_142abfec0 {
struct GlobalObject;
extern GlobalObject DAT_145ada268;
void FUN_1411c9090(GlobalObject* object);
void FUN_142bed570();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142abfec0()
{
    FUN_1411c9090(&DAT_145ada268);
    return FUN_142936bcc(FUN_142bed570);
}
}   // namespace f4m_142abfec0

// @f4 0x142abfee0
namespace f4m_142abfee0 {
extern float DAT_145ada20c;
extern float DAT_145ada2c0;
extern float DAT_145ada2c4;
extern float DAT_145ada2c8;

void FUN_142abfee0()
{
	DAT_145ada2c0 = DAT_145ada20c;
	DAT_145ada2c4 = DAT_145ada20c;
	DAT_145ada2c8 = DAT_145ada20c;
}
}   // namespace f4m_142abfee0

// @f4 0x142abff10
namespace f4m_142abff10 {
extern float DAT_1437ec4e0;
extern float DAT_145ada2b0;
extern float DAT_145ada2b4;
extern float DAT_145ada2b8;

void FUN_142abff10()
{
	DAT_145ada2b0 = DAT_1437ec4e0;
	DAT_145ada2b4 = DAT_1437ec4e0;
	DAT_145ada2b8 = DAT_1437ec4e0;
}
}   // namespace f4m_142abff10

// @f4 0x142abff40
namespace f4m_142abff40 {
extern unsigned char DAT_1438cd038[];
void FUN_142bed6d0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abff40() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bed6d0);
}
}   // namespace f4m_142abff40

// @f4 0x142abff70
namespace f4m_142abff70 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abff70()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abff70

// @f4 0x142abff80
namespace f4m_142abff80 {
void FUN_142936bcc(void (*)());
void FUN_142bed730();

void FUN_142abff80()
{
    FUN_142936bcc(FUN_142bed730);
}
}   // namespace f4m_142abff80

// @f4 0x142abff90
namespace f4m_142abff90 {
void FUN_142936bcc(void (*)());
void FUN_142bed740();

void FUN_142abff90()
{
    FUN_142936bcc(FUN_142bed740);
}
}   // namespace f4m_142abff90

// @f4 0x142abffa0
namespace f4m_142abffa0 {
void FUN_142936bcc(void (*)());
void FUN_142bed750();

void FUN_142abffa0()
{
    FUN_142936bcc(FUN_142bed750);
}
}   // namespace f4m_142abffa0

// @f4 0x142abffb0
namespace f4m_142abffb0 {
extern char DAT_142bed760;
void FUN_142936bcc(void *object);

void FUN_142abffb0() { FUN_142936bcc(&DAT_142bed760); }
}   // namespace f4m_142abffb0

// @f4 0x142abffc0
namespace f4m_142abffc0 {
extern float DAT_145ada488;
extern float DAT_145ada494;

// Derives one global setting from another at startup.
void FUN_142abffc0()
{
    DAT_145ada494 = DAT_145ada488 * 15.0f;
}
}   // namespace f4m_142abffc0

// @f4 0x142abffe0
namespace f4m_142abffe0 {
extern float DAT_1437ef9d0;
extern float DAT_145ada488;

void FUN_142abffe0()
{
    DAT_145ada488 = DAT_1437ef9d0;
}
}   // namespace f4m_142abffe0

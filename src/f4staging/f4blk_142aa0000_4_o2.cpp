// src/f4staging/f4blk_142aa0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <xmmintrin.h>

// @f4 0x142aa4010
namespace f4m_142aa4010 {
extern float DAT_145ac64fc;
extern float DAT_145ac6514;

void FUN_142aa4010()
{
    DAT_145ac6514 = DAT_145ac64fc;
}
}   // namespace f4m_142aa4010

// @f4 0x142aa4030
namespace f4m_142aa4030 {
extern float DAT_145ac6504;
extern float DAT_145ac6540;
extern float DAT_145ac6544;
extern float DAT_145ac6548;

void FUN_142aa4030()
{
	DAT_145ac6540 = DAT_145ac6504;
	DAT_145ac6544 = DAT_145ac6504;
	DAT_145ac6548 = DAT_145ac6504;
}
}   // namespace f4m_142aa4030

// @f4 0x142aa4060
namespace f4m_142aa4060 {
extern float DAT_143790600;
extern float DAT_145ac6530;
extern float DAT_145ac6534;
extern float DAT_145ac6538;

void FUN_142aa4060()
{
	DAT_145ac6530 = DAT_143790600;
	DAT_145ac6534 = DAT_143790600;
	DAT_145ac6538 = DAT_143790600;
}
}   // namespace f4m_142aa4060

// @f4 0x142aa4090
namespace f4m_142aa4090 {
extern unsigned char DAT_1438cd038[];
void FUN_142bdc7f0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aa4090() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bdc7f0);
}
}   // namespace f4m_142aa4090

// @f4 0x142aa40c0
namespace f4m_142aa40c0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aa40c0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aa40c0

// @f4 0x142aa40d0
namespace f4m_142aa40d0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aa40d0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142aa40d0

// @f4 0x142aa4120
namespace f4m_142aa4120 {
void FUN_142bdc850();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa4120()
{
    FUN_142936bcc(FUN_142bdc850);
}
}   // namespace f4m_142aa4120

// @f4 0x142aa4130
namespace f4m_142aa4130 {
void FUN_142bdc860();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa4130()
{
    FUN_142936bcc(FUN_142bdc860);
}
}   // namespace f4m_142aa4130

// @f4 0x142aa4140
namespace f4m_142aa4140 {
void FUN_142bdc870();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa4140()
{
    FUN_142936bcc(FUN_142bdc870);
}
}   // namespace f4m_142aa4140

// @f4 0x142aa4150
namespace f4m_142aa4150 {
void FUN_142bdc880();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa4150()
{
    FUN_142936bcc(FUN_142bdc880);
}
}   // namespace f4m_142aa4150

// @f4 0x142aa4160
namespace f4m_142aa4160 {
void FUN_142bdc890();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa4160()
{
    FUN_142936bcc(FUN_142bdc890);
}
}   // namespace f4m_142aa4160

// @f4 0x142aa4170
namespace f4m_142aa4170 {
void FUN_142bdc8a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa4170()
{
    FUN_142936bcc(FUN_142bdc8a0);
}
}   // namespace f4m_142aa4170

// @f4 0x142aa4180
namespace f4m_142aa4180 {
void DAT_142bdc8b0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790748 is statically initialised with the `anonymous namespace'::ActorItemEquippedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ActorItemEquippedToMiscStatHandler object.
int RegisterExitDestructor_ActorItemEquippedToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdc8b0);
}
}   // namespace f4m_142aa4180

// @f4 0x142aa4190
namespace f4m_142aa4190 {
void DAT_142bdc8c0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790738 is statically initialised with the `anonymous namespace'::ActorKillToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ActorKillToMiscStatHandler object.
int RegisterExitDestructor_ActorKillToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdc8c0);
}
}   // namespace f4m_142aa4190

// @f4 0x142aa41a0
namespace f4m_142aa41a0 {
void DAT_142bdc8d0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790870 is statically initialised with the MiscStatIncrementer<AssaultCrime::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<AssaultCrime::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_AssaultCrimeEvent()
{
    return FUN_142936bcc(DAT_142bdc8d0);
}
}   // namespace f4m_142aa41a0

// @f4 0x142aa41b0
namespace f4m_142aa41b0 {
void DAT_142bdc8e0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790858 is statically initialised with the MiscStatIncrementer<BobbleheadCollected::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<BobbleheadCollected::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_BobbleheadCollectedEvent()
{
    return FUN_142936bcc(DAT_142bdc8e0);
}
}   // namespace f4m_142aa41b0

// @f4 0x142aa41c0
namespace f4m_142aa41c0 {
void DAT_142bdc8f0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790768 is statically initialised with the `anonymous namespace'::BookReadToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::BookReadToMiscStatHandler object.
int RegisterExitDestructor_BookReadToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdc8f0);
}
}   // namespace f4m_142aa41c0

// @f4 0x142aa41d0
namespace f4m_142aa41d0 {
void DAT_142bdc900();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790770 is statically initialised with the `anonymous namespace'::ChestLootedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ChestLootedToMiscStatHandler object.
int RegisterExitDestructor_ChestLootedToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdc900);
}
}   // namespace f4m_142aa41d0

// @f4 0x142aa41e0
namespace f4m_142aa41e0 {
void DAT_142bdc910();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790828 is statically initialised with the MiscStatIncrementer<CorpseEaten::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<CorpseEaten::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_CorpseEatenEvent()
{
    return FUN_142936bcc(DAT_142bdc910);
}
}   // namespace f4m_142aa41e0

// @f4 0x142aa41f0
namespace f4m_142aa41f0 {
void DAT_142bdc920();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907c0 is statically initialised with the `anonymous namespace'::CriticalHitToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::CriticalHitToMiscStatHandler object.
int RegisterExitDestructor_CriticalHitToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdc920);
}
}   // namespace f4m_142aa41f0

// @f4 0x142aa4200
namespace f4m_142aa4200 {
extern float DAT_145ac6568;
extern float DAT_142c494e8;
extern float DAT_145ac6574;

void FUN_142aa4200()
{
	DAT_145ac6574 = DAT_142c494e8 * DAT_145ac6568;
}
}   // namespace f4m_142aa4200

// @f4 0x142aa4220
namespace f4m_142aa4220 {
extern float DAT_1437906f0;
extern float DAT_145ac6568;

void FUN_142aa4220()
{
    DAT_145ac6568 = DAT_1437906f0;
}
}   // namespace f4m_142aa4220

// @f4 0x142aa4240
namespace f4m_142aa4240 {
void DAT_142bdc930();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907b8 is statically initialised with the `anonymous namespace'::DaysPassedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::DaysPassedToMiscStatHandler object.
int RegisterExitDestructor_DaysPassedToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdc930);
}
}   // namespace f4m_142aa4240

// @f4 0x142aa4250
namespace f4m_142aa4250 {
void DAT_142bdc940();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907c8 is statically initialised with the `anonymous namespace'::DisarmedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::DisarmedToMiscStatHandler object.
int RegisterExitDestructor_DisarmedToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdc940);
}
}   // namespace f4m_142aa4250

// @f4 0x142aa4260
namespace f4m_142aa4260 {
void DAT_142bdc950();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1437908b8 is statically initialised with the MiscStatIncrementer<LocationCleared::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<LocationCleared::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_LocationClearedEvent()
{
    return FUN_142936bcc(DAT_142bdc950);
}
}   // namespace f4m_142aa4260

// @f4 0x142aa4270
namespace f4m_142aa4270 {
extern unsigned char DAT_145ac6560[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa4270()
{
	FUN_1414a5bf0(DAT_145ac6560, 0);
}
}   // namespace f4m_142aa4270

// @f4 0x142aa4280
namespace f4m_142aa4280 {
void DAT_142bdc960();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907a8 is statically initialised with the `anonymous namespace'::FatmanDeathsToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::FatmanDeathsToMiscStatHandler object.
int RegisterExitDestructor_FatmanDeathsToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdc960);
}
}   // namespace f4m_142aa4280

// @f4 0x142aa4290
namespace f4m_142aa4290 {
void DAT_142bdc970();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790750 is statically initialised with the `anonymous namespace'::FusionCoreConsumedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::FusionCoreConsumedToMiscStatHandler object.
int RegisterExitDestructor_FusionCoreConsumedToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdc970);
}
}   // namespace f4m_142aa4290

// @f4 0x142aa42a0
namespace f4m_142aa42a0 {
void DAT_142bdc980();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790758 is statically initialised with the `anonymous namespace'::FusionCoreEjectedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::FusionCoreEjectedToMiscStatHandler object.
int RegisterExitDestructor_FusionCoreEjectedToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdc980);
}
}   // namespace f4m_142aa42a0

// @f4 0x142aa42b0
namespace f4m_142aa42b0 {
void DAT_142bdc990();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790730 is statically initialised with the `anonymous namespace'::HarvestToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::HarvestToMiscStatHandler object.
int RegisterExitDestructor_HarvestToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdc990);
}
}   // namespace f4m_142aa42b0

// @f4 0x142aa42c0
namespace f4m_142aa42c0 {
void DAT_142bdc9a0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907b0 is statically initialised with the `anonymous namespace'::HoursPassedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::HoursPassedToMiscStatHandler object.
int RegisterExitDestructor_HoursPassedToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdc9a0);
}
}   // namespace f4m_142aa42c0

// @f4 0x142aa42d0
namespace f4m_142aa42d0 {
void DAT_142bdc9b0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790788 is statically initialised with the `anonymous namespace'::InventoryKillStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::InventoryKillStatHandler object.
int RegisterExitDestructor_InventoryKillStatHandler()
{
    return FUN_142936bcc(DAT_142bdc9b0);
}
}   // namespace f4m_142aa42d0

// @f4 0x142aa42e0
namespace f4m_142aa42e0 {
void DAT_142bdc9c0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790778 is statically initialised with the `anonymous namespace'::InventoryToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::InventoryToMiscStatHandler object.
int RegisterExitDestructor_InventoryToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdc9c0);
}
}   // namespace f4m_142aa42e0

// @f4 0x142aa42f0
namespace f4m_142aa42f0 {
void DAT_142bdc9d0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1437908d0 is statically initialised with the MiscStatIncrementer<InvestmentMade::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<InvestmentMade::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_InvestmentMadeEvent()
{
    return FUN_142936bcc(DAT_142bdc9d0);
}
}   // namespace f4m_142aa42f0

// @f4 0x142aa4300
namespace f4m_142aa4300 {
void DAT_142bdc9e0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907f0 is statically initialised with the `anonymous namespace'::ItemCraftedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ItemCraftedToMiscStatHandler object.
int RegisterExitDestructor_ItemCraftedToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdc9e0);
}
}   // namespace f4m_142aa4300

// @f4 0x142aa4310
namespace f4m_142aa4310 {
void DAT_142bdc9f0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790800 is statically initialised with the `anonymous namespace'::ItemPlacedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ItemPlacedToMiscStatHandler object.
int RegisterExitDestructor_ItemPlacedToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdc9f0);
}
}   // namespace f4m_142aa4310

// @f4 0x142aa4320
namespace f4m_142aa4320 {
void DAT_142bdca00();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907f8 is statically initialised with the `anonymous namespace'::ItemScrappedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ItemScrappedToMiscStatHandler object.
int RegisterExitDestructor_ItemScrappedToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdca00);
}
}   // namespace f4m_142aa4320

// @f4 0x142aa4330
namespace f4m_142aa4330 {
void DAT_142bdca10();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907d8 is statically initialised with the `anonymous namespace'::ItemsPickpocketedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ItemsPickpocketedToMiscStatHandler object.
int RegisterExitDestructor_ItemsPickpocketedToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdca10);
}
}   // namespace f4m_142aa4330

// @f4 0x142aa4340
namespace f4m_142aa4340 {
void DAT_142bdca20();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907e8 is statically initialised with the `anonymous namespace'::ItemsStolenToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ItemsStolenToMiscStatHandler object.
int RegisterExitDestructor_ItemsStolenToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdca20);
}
}   // namespace f4m_142aa4340

// @f4 0x142aa4350
namespace f4m_142aa4350 {
void DAT_142bdca30();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790780 is statically initialised with the `anonymous namespace'::JunkItemFoundStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::JunkItemFoundStatHandler object.
int RegisterExitDestructor_JunkItemFoundStatHandler()
{
    return FUN_142936bcc(DAT_142bdca30);
}
}   // namespace f4m_142aa4350

// @f4 0x142aa4360
namespace f4m_142aa4360 {
void DAT_142bdca40();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790818 is statically initialised with the `anonymous namespace'::LevelIncreaseToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::LevelIncreaseToMiscStatHandler object.
int RegisterExitDestructor_LevelIncreaseToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdca40);
}
}   // namespace f4m_142aa4360

// @f4 0x142aa4370
namespace f4m_142aa4370 {
void DAT_142bdca50();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790820 is statically initialised with the `anonymous namespace'::LocationDiscoveryMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::LocationDiscoveryMiscStatHandler object.
int RegisterExitDestructor_LocationDiscoveryMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdca50);
}
}   // namespace f4m_142aa4370

// @f4 0x142aa4380
namespace f4m_142aa4380 {
void DAT_142bdca60();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1437908a0 is statically initialised with the MiscStatIncrementer<LocksPicked::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<LocksPicked::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_LocksPickedEvent()
{
    return FUN_142936bcc(DAT_142bdca60);
}
}   // namespace f4m_142aa4380

// @f4 0x142aa4390
namespace f4m_142aa4390 {
void DAT_142bdca70();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790808 is statically initialised with the `anonymous namespace'::MineDisarmedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::MineDisarmedToMiscStatHandler object.
int RegisterExitDestructor_MineDisarmedToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdca70);
}
}   // namespace f4m_142aa4390

// @f4 0x142aa43a0
namespace f4m_142aa43a0 {
void DAT_142bdca80();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790888 is statically initialised with the MiscStatIncrementer<MurderCrime::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<MurderCrime::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_MurderCrimeEvent()
{
    return FUN_142936bcc(DAT_142bdca80);
}
}   // namespace f4m_142aa43a0

// @f4 0x142aa43b0
namespace f4m_142aa43b0 {
void DAT_142bdca90();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790810 is statically initialised with the `anonymous namespace'::MysteriousStrangerToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::MysteriousStrangerToMiscStatHandler object.
int RegisterExitDestructor_MysteriousStrangerToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdca90);
}
}   // namespace f4m_142aa43b0

// @f4 0x142aa43c0
namespace f4m_142aa43c0 {
void DAT_142bdcaa0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790798 is statically initialised with the `anonymous namespace'::ObjectiveStateToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ObjectiveStateToMiscStatHandler object.
int RegisterExitDestructor_ObjectiveStateToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdcaa0);
}
}   // namespace f4m_142aa43c0

// @f4 0x142aa43d0
namespace f4m_142aa43d0 {
void DAT_142bdcab0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790760 is statically initialised with the `anonymous namespace'::PlayerAddictedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::PlayerAddictedToMiscStatHandler object.
int RegisterExitDestructor_PlayerAddictedToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdcab0);
}
}   // namespace f4m_142aa43d0

// @f4 0x142aa43e0
namespace f4m_142aa43e0 {
void DAT_142bdcac0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790790 is statically initialised with the `anonymous namespace'::QuestStatusToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::QuestStatusToMiscStatHandler object.
int RegisterExitDestructor_QuestStatusToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdcac0);
}
}   // namespace f4m_142aa43e0

// @f4 0x142aa43f0
namespace f4m_142aa43f0 {
void DAT_142bdcad0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1437908e8 is statically initialised with the MiscStatIncrementer<RicochetHit::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<RicochetHit::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_RicochetHitEvent()
{
    return FUN_142936bcc(DAT_142bdcad0);
}
}   // namespace f4m_142aa43f0

// @f4 0x142aa4400
namespace f4m_142aa4400 {
void DAT_142bdcae0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143790840 is statically initialised with the MiscStatIncrementer<SandmanKill::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<SandmanKill::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_SandmanKillEvent()
{
    return FUN_142936bcc(DAT_142bdcae0);
}
}   // namespace f4m_142aa4400

// @f4 0x142aa4410
namespace f4m_142aa4410 {
void DAT_142bdcaf0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907d0 is statically initialised with the `anonymous namespace'::SpeechChallengeSucceededStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::SpeechChallengeSucceededStatHandler object.
int RegisterExitDestructor_SpeechChallengeSucceededStatHandler()
{
    return FUN_142936bcc(DAT_142bdcaf0);
}
}   // namespace f4m_142aa4410

// @f4 0x142aa4420
namespace f4m_142aa4420 {
void DAT_142bdcb00();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907e0 is statically initialised with the `anonymous namespace'::TerminalsHackedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::TerminalsHackedToMiscStatHandler object.
int RegisterExitDestructor_TerminalsHackedToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdcb00);
}
}   // namespace f4m_142aa4420

// @f4 0x142aa4430
namespace f4m_142aa4430 {
void DAT_142bdcb10();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907a0 is statically initialised with the `anonymous namespace'::TrespassToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::TrespassToMiscStatHandler object.
int RegisterExitDestructor_TrespassToMiscStatHandler()
{
    return FUN_142936bcc(DAT_142bdcb10);
}
}   // namespace f4m_142aa4430

// @f4 0x142aa4440
namespace f4m_142aa4440 {
extern float DAT_143790724;
extern float DAT_145ac657c;

float FUN_142aa4440()
{
    DAT_145ac657c = 1.0f / DAT_143790724;
    return 1.0f / DAT_143790724;
}
}   // namespace f4m_142aa4440

// @f4 0x142aa4460
namespace f4m_142aa4460 {
extern float DAT_145ac6574;
extern float DAT_145ac6578;

void FUN_142aa4460()
{
    DAT_145ac6578 = DAT_145ac6574;
}
}   // namespace f4m_142aa4460

// @f4 0x142aa4480
namespace f4m_142aa4480 {
extern float DAT_145ac6568;
extern float DAT_145ac656c;

void FUN_142aa4480()
{
    DAT_145ac656c = DAT_145ac6568;
}
}   // namespace f4m_142aa4480

// @f4 0x142aa44a0
namespace f4m_142aa44a0 {
extern float DAT_145ac6568;
extern float DAT_145ac6570;

void FUN_142aa44a0()
{
    DAT_145ac6570 = DAT_145ac6568;
}
}   // namespace f4m_142aa44a0

// @f4 0x142aa44c0
namespace f4m_142aa44c0 {
extern float DAT_145ac657c;
extern float DAT_145ac6590;
extern float DAT_145ac6594;
extern float DAT_145ac6598;

void FUN_142aa44c0()
{
	DAT_145ac6590 = DAT_145ac657c;
	DAT_145ac6594 = DAT_145ac657c;
	DAT_145ac6598 = DAT_145ac657c;
}
}   // namespace f4m_142aa44c0

// @f4 0x142aa44f0
namespace f4m_142aa44f0 {
extern float DAT_143790724;
extern float DAT_145ac6580;
extern float DAT_145ac6584;
extern float DAT_145ac6588;

void FUN_142aa44f0()
{
	DAT_145ac6580 = DAT_143790724;
	DAT_145ac6584 = DAT_143790724;
	DAT_145ac6588 = DAT_143790724;
}
}   // namespace f4m_142aa44f0

// @f4 0x142aa4520
namespace f4m_142aa4520 {
extern unsigned char DAT_1438cd038[];
void FUN_142bdcb20();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aa4520() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bdcb20);
}
}   // namespace f4m_142aa4520

// @f4 0x142aa4550
namespace f4m_142aa4550 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aa4550()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aa4550

// @f4 0x142aa4560
namespace f4m_142aa4560 {
void DAT_142bdcb80();
int FUN_142936bcc(void (*cleanup)());

int FUN_142aa4560()
{
    return FUN_142936bcc(DAT_142bdcb80);
}
}   // namespace f4m_142aa4560

// @f4 0x142aa4570
namespace f4m_142aa4570 {
void FUN_142bdcb90();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa4570()
{
    FUN_142936bcc(FUN_142bdcb90);
}
}   // namespace f4m_142aa4570

// @f4 0x142aa4580
namespace f4m_142aa4580 {
void FUN_142bdcba0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa4580()
{
    FUN_142936bcc(FUN_142bdcba0);
}
}   // namespace f4m_142aa4580

// @f4 0x142aa4590
namespace f4m_142aa4590 {
void FUN_142bdcbb0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa4590()
{
    FUN_142936bcc(FUN_142bdcbb0);
}
}   // namespace f4m_142aa4590

// @f4 0x142aa45a0
namespace f4m_142aa45a0 {
void FUN_142bdcbc0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa45a0()
{
    FUN_142936bcc(FUN_142bdcbc0);
}
}   // namespace f4m_142aa45a0

// @f4 0x142aa45b0
namespace f4m_142aa45b0 {
extern unsigned char DAT_145ac6660[];
void FUN_141caece0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bdcbd0();

void FUN_142aa45b0()
{
    FUN_141caece0(DAT_145ac6660);
    FUN_142936bcc(FUN_142bdcbd0);
}
}   // namespace f4m_142aa45b0

// @f4 0x142aa45d0
namespace f4m_142aa45d0 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_145ac6638;
extern float DAT_145ac663c;
extern float DAT_145ac6640;

void FUN_142aa45d0()
{
    DAT_145ac6638 = DAT_145c08da0;
    DAT_145ac663c = DAT_145c08da4;
    DAT_145ac6640 = DAT_145c08da8;
}
}   // namespace f4m_142aa45d0

// @f4 0x142aa4610
namespace f4m_142aa4610 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_143791ed8;   // INISetting "bUseTextureUpgrade:LOD"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdcbe0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseTextureUpgrade:LOD": registers it with the INISettingCollection.
// src: STRING "bUseTextureUpgrade:LOD" (the key of the setting at DAT_143791ed8)
void InitINISetting_bUseTextureUpgrade_LOD()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143791ed8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdcbe0);
}
}   // namespace f4m_142aa4610

// @f4 0x142aa4670
namespace f4m_142aa4670 {
void DAT_142bdcc20();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143791ed0 is statically initialised with the `anonymous namespace'::CellDetachWatcher vtable)
// Registers the exit-time destructor of that `anonymous namespace'::CellDetachWatcher object.
int RegisterExitDestructor_CellDetachWatcher()
{
    return FUN_142936bcc(DAT_142bdcc20);
}
}   // namespace f4m_142aa4670

// @f4 0x142aa4680
namespace f4m_142aa4680 {
extern float DAT_145ac65e8;
extern float DAT_142c494e8;
extern float DAT_145ac65f4;

void FUN_142aa4680()
{
	DAT_145ac65f4 = DAT_142c494e8 * DAT_145ac65e8;
}
}   // namespace f4m_142aa4680

// @f4 0x142aa46a0
namespace f4m_142aa46a0 {
extern float DAT_143791dd4;
extern float DAT_145ac65e8;

void FUN_142aa46a0()
{
    DAT_145ac65e8 = DAT_143791dd4;
}
}   // namespace f4m_142aa46a0

// @f4 0x142aa46c0
namespace f4m_142aa46c0 {
// One element of the global array: an allocator block followed by the element
// count (the BSTArray layout).  src: reasoned name
struct GlobalArray
{
    uint8_t m_auAllocator[0x10];  // 0x00
    uint8_t m_auBase[8];          // 0x10
};

// The global array being constructed.  src: reasoned name
extern "C" uint8_t DAT_145ac6600[];

// BSTArray constructors.  src: reasoned name
extern "C" void FUN_141b10fd0(void* allocator);
extern "C" void FUN_141b10d00(void* base);

// The array's atexit destructor and the registration routine.  src: reasoned name
extern "C" void FUN_142bdcc30(void);
extern "C" void FUN_142936bcc(void (*function)(void));

// src: reasoned name — constructs the two global arrays and registers their
// destructor.
void FUN_142aa46c0()
{
    GlobalArray* array = (GlobalArray*)DAT_145ac6600;
    int i = 1;
    do
    {
        FUN_141b10fd0(array->m_auAllocator);
        FUN_141b10d00(array->m_auBase);
        ++array;
    } while (--i >= 0);

    FUN_142936bcc(FUN_142bdcc30);
}
}   // namespace f4m_142aa46c0

// @f4 0x142aa4710
namespace f4m_142aa4710 {
extern unsigned char DAT_145ac65e0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa4710()
{
	FUN_1414a5bf0(DAT_145ac65e0, 0);
}
}   // namespace f4m_142aa4710

// @f4 0x142aa4720
namespace f4m_142aa4720 {
extern int DAT_145ac6634;

void FUN_142aa4720()
{
    DAT_145ac6634 = 0;
}
}   // namespace f4m_142aa4720

// @f4 0x142aa4730
namespace f4m_142aa4730 {
void DAT_142bdcca0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143791ef8 is statically initialised with the ProcessObjectsDetached vtable)
// Registers the exit-time destructor of that ProcessObjectsDetached object.
int RegisterExitDestructor_ProcessObjectsDetached()
{
    return FUN_142936bcc(DAT_142bdcca0);
}
}   // namespace f4m_142aa4730

// @f4 0x142aa4740
namespace f4m_142aa4740 {
void DAT_142bdccc0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143791f28 is statically initialised with the ProcessObjects1 vtable)
// Registers the exit-time destructor of that ProcessObjects1 object.
int RegisterExitDestructor_ProcessObjects1()
{
    return FUN_142936bcc(DAT_142bdccc0);
}
}   // namespace f4m_142aa4740

// @f4 0x142aa4750
namespace f4m_142aa4750 {
void DAT_142bdcce0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143791f58 is statically initialised with the ProcessObjects2 vtable)
// Registers the exit-time destructor of that ProcessObjects2 object.
int RegisterExitDestructor_ProcessObjects2()
{
    return FUN_142936bcc(DAT_142bdcce0);
}
}   // namespace f4m_142aa4750

// @f4 0x142aa4760
namespace f4m_142aa4760 {
void DAT_142bdcd00();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143791f88 is statically initialised with the ProcessObjects3 vtable)
// Registers the exit-time destructor of that ProcessObjects3 object.
int RegisterExitDestructor_ProcessObjects3()
{
    return FUN_142936bcc(DAT_142bdcd00);
}
}   // namespace f4m_142aa4760

// @f4 0x142aa4770
namespace f4m_142aa4770 {
void DAT_142bdcd20();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143791fb8 is statically initialised with the ProcessObjects4 vtable)
// Registers the exit-time destructor of that ProcessObjects4 object.
int RegisterExitDestructor_ProcessObjects4()
{
    return FUN_142936bcc(DAT_142bdcd20);
}
}   // namespace f4m_142aa4770

// @f4 0x142aa4780
namespace f4m_142aa4780 {
void DAT_142bdcd40();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143792048 is statically initialised with the ProcessObjectsDecals vtable)
// Registers the exit-time destructor of that ProcessObjectsDecals object.
int RegisterExitDestructor_ProcessObjectsDecals()
{
    return FUN_142936bcc(DAT_142bdcd40);
}
}   // namespace f4m_142aa4780

// @f4 0x142aa4790
namespace f4m_142aa4790 {
void DAT_142bdcd60();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143792018 is statically initialised with the ProcessObjectsGrass vtable)
// Registers the exit-time destructor of that ProcessObjectsGrass object.
int RegisterExitDestructor_ProcessObjectsGrass()
{
    return FUN_142936bcc(DAT_142bdcd60);
}
}   // namespace f4m_142aa4790

// @f4 0x142aa47a0
namespace f4m_142aa47a0 {
void DAT_142bdcd80();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143791fe8 is statically initialised with the ProcessObjectsLOD vtable)
// Registers the exit-time destructor of that ProcessObjectsLOD object.
int RegisterExitDestructor_ProcessObjectsLOD()
{
    return FUN_142936bcc(DAT_142bdcd80);
}
}   // namespace f4m_142aa47a0

// @f4 0x142aa47b0
namespace f4m_142aa47b0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_143791eb8;   // INISetting "bDegradeDetachedTextures:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdcda0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDegradeDetachedTextures:General": registers it with the INISettingCollection.
// src: STRING "bDegradeDetachedTextures:General" (the key of the setting at DAT_143791eb8)
void InitINISetting_bDegradeDetachedTextures_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143791eb8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdcda0);
}
}   // namespace f4m_142aa47b0

// @f4 0x142aa4810
namespace f4m_142aa4810 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_143791e28;   // INISetting "bForceUpdateDiffuseOnly:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdcde0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceUpdateDiffuseOnly:General": registers it with the INISettingCollection.
// src: STRING "bForceUpdateDiffuseOnly:General" (the key of the setting at DAT_143791e28)
void InitINISetting_bForceUpdateDiffuseOnly_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143791e28);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdcde0);
}
}   // namespace f4m_142aa4810

// @f4 0x142aa4870
namespace f4m_142aa4870 {
extern float DAT_143791e08;
extern float DAT_145ac65fc;

float FUN_142aa4870()
{
    DAT_145ac65fc = 1.0f / DAT_143791e08;
    return 1.0f / DAT_143791e08;
}
}   // namespace f4m_142aa4870

// @f4 0x142aa4890
namespace f4m_142aa4890 {
extern float DAT_145ac65f4;
extern float DAT_145ac65f8;

void FUN_142aa4890()
{
    DAT_145ac65f8 = DAT_145ac65f4;
}
}   // namespace f4m_142aa4890

// @f4 0x142aa48b0
namespace f4m_142aa48b0 {
extern float DAT_145ac65e8;
extern float DAT_145ac65ec;

void FUN_142aa48b0()
{
    DAT_145ac65ec = DAT_145ac65e8;
}
}   // namespace f4m_142aa48b0

// @f4 0x142aa48d0
namespace f4m_142aa48d0 {
extern float DAT_145ac65e8;
extern float DAT_145ac65f0;

void FUN_142aa48d0()
{
    DAT_145ac65f0 = DAT_145ac65e8;
}
}   // namespace f4m_142aa48d0

// @f4 0x142aa49d0
namespace f4m_142aa49d0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_143791e40;   // INISetting "iTextureDegradeDistance0:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdcea0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iTextureDegradeDistance0:General": registers it with the INISettingCollection.
// src: STRING "iTextureDegradeDistance0:General" (the key of the setting at DAT_143791e40)
void InitINISetting_iTextureDegradeDistance0_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143791e40);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdcea0);
}
}   // namespace f4m_142aa49d0

// @f4 0x142aa4a30
namespace f4m_142aa4a30 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_143791e58;   // INISetting "iTextureDegradeDistance1:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdcee0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iTextureDegradeDistance1:General": registers it with the INISettingCollection.
// src: STRING "iTextureDegradeDistance1:General" (the key of the setting at DAT_143791e58)
void InitINISetting_iTextureDegradeDistance1_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143791e58);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdcee0);
}
}   // namespace f4m_142aa4a30

// @f4 0x142aa4a90
namespace f4m_142aa4a90 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_143791e70;   // INISetting "iTextureUpgradeDistance0:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdcf20();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iTextureUpgradeDistance0:General": registers it with the INISettingCollection.
// src: STRING "iTextureUpgradeDistance0:General" (the key of the setting at DAT_143791e70)
void InitINISetting_iTextureUpgradeDistance0_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143791e70);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdcf20);
}
}   // namespace f4m_142aa4a90

// @f4 0x142aa4af0
namespace f4m_142aa4af0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_143791e88;   // INISetting "iTextureUpgradeDistance1:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdcf60();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iTextureUpgradeDistance1:General": registers it with the INISettingCollection.
// src: STRING "iTextureUpgradeDistance1:General" (the key of the setting at DAT_143791e88)
void InitINISetting_iTextureUpgradeDistance1_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143791e88);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdcf60);
}
}   // namespace f4m_142aa4af0

// @f4 0x142aa4b50
namespace f4m_142aa4b50 {
extern float DAT_145ac65fc;
extern float DAT_145ac6690;
extern float DAT_145ac6694;
extern float DAT_145ac6698;

void FUN_142aa4b50()
{
	DAT_145ac6690 = DAT_145ac65fc;
	DAT_145ac6694 = DAT_145ac65fc;
	DAT_145ac6698 = DAT_145ac65fc;
}
}   // namespace f4m_142aa4b50

// @f4 0x142aa4b80
namespace f4m_142aa4b80 {
extern float DAT_143791e08;
extern float DAT_145ac6680;
extern float DAT_145ac6684;
extern float DAT_145ac6688;

void FUN_142aa4b80()
{
	DAT_145ac6680 = DAT_143791e08;
	DAT_145ac6684 = DAT_143791e08;
	DAT_145ac6688 = DAT_143791e08;
}
}   // namespace f4m_142aa4b80

// @f4 0x142aa4bb0
namespace f4m_142aa4bb0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bdcfb0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aa4bb0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bdcfb0);
}
}   // namespace f4m_142aa4bb0

// @f4 0x142aa4be0
namespace f4m_142aa4be0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aa4be0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aa4be0

// @f4 0x142aa4bf0
namespace f4m_142aa4bf0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aa4bf0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142aa4bf0

// @f4 0x142aa4c40
namespace f4m_142aa4c40 {
void FUN_142bdd010();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa4c40()
{
    FUN_142936bcc(FUN_142bdd010);
}
}   // namespace f4m_142aa4c40

// @f4 0x142aa4c50
namespace f4m_142aa4c50 {
void FUN_142bdd020();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa4c50()
{
    FUN_142936bcc(FUN_142bdd020);
}
}   // namespace f4m_142aa4c50

// @f4 0x142aa4c60
namespace f4m_142aa4c60 {
void FUN_142bdd030();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa4c60()
{
    FUN_142936bcc(FUN_142bdd030);
}
}   // namespace f4m_142aa4c60

// @f4 0x142aa4c70
namespace f4m_142aa4c70 {
void FUN_142bdd040();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa4c70()
{
    FUN_142936bcc(FUN_142bdd040);
}
}   // namespace f4m_142aa4c70

// @f4 0x142aa4c80
namespace f4m_142aa4c80 {
void FUN_142bdd050();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa4c80()
{
    FUN_142936bcc(FUN_142bdd050);
}
}   // namespace f4m_142aa4c80

// @f4 0x142aa4c90
namespace f4m_142aa4c90 {
void FUN_142bdd060();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa4c90()
{
    FUN_142936bcc(FUN_142bdd060);
}
}   // namespace f4m_142aa4c90

// @f4 0x142aa4ca0
namespace f4m_142aa4ca0 {
void FUN_142bdd070();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa4ca0()
{
    FUN_142936bcc(FUN_142bdd070);
}
}   // namespace f4m_142aa4ca0

// @f4 0x142aa4cb0
namespace f4m_142aa4cb0 {
void FUN_142bdd080();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa4cb0()
{
    FUN_142936bcc(FUN_142bdd080);
}
}   // namespace f4m_142aa4cb0

// @f4 0x142aa4cc0
namespace f4m_142aa4cc0 {
extern unsigned char DAT_1458cd050[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bdd090();

void FUN_142aa4cc0()
{
    FUN_141b41ca0(DAT_1458cd050);
    FUN_142936bcc(FUN_142bdd090);
}
}   // namespace f4m_142aa4cc0

// @f4 0x142aa4d40
namespace f4m_142aa4d40 {
void FUN_142bdd0a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa4d40()
{
    FUN_142936bcc(FUN_142bdd0a0);
}
}   // namespace f4m_142aa4d40

// @f4 0x142aa4d50
namespace f4m_142aa4d50 {
// src: PC_PDB_2019 0x142aa4d50
// AttachReference::`dynamic initializer for 'BGSAttachReferenceEventSource''

extern volatile unsigned long long DAT_145ac6730;
extern volatile unsigned int DAT_145ac6734;
extern char DAT_145ac6738[];
extern char DAT_145ac6748[];
extern char DAT_145ac6750[];
extern char DAT_145ac6760[];
extern char DAT_145ac6768[];
extern char DAT_145ac6778[];
extern char DAT_145ac6780[];
extern void DAT_142bdd0b0();

extern "C" {
    void FUN_141b10fd0(void*);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
    void FUN_141b10d00(void*);   // BSTArrayBase::BSTArrayBase
}

// src: PC_PDB_2019 0x142aa4d50
namespace AttachReference {
void dynamic_initializer_for_BGSAttachReferenceEventSource() {
    DAT_145ac6734 = 0;
    unsigned long long guard = DAT_145ac6730;
    (void)guard;
    FUN_141b10fd0(DAT_145ac6738);
    FUN_141b10d00(DAT_145ac6748);
    FUN_141b10fd0(DAT_145ac6750);
    FUN_141b10d00(DAT_145ac6760);
    FUN_141b10fd0(DAT_145ac6768);
    FUN_141b10d00(DAT_145ac6778);
    *(char*)DAT_145ac6780 = 0;
    atexit(DAT_142bdd0b0);
}
}
}   // namespace f4m_142aa4d50

// @f4 0x142aa4dd0
namespace f4m_142aa4dd0 {
extern int DAT_145ac6704;

void FUN_142aa4dd0()
{
    DAT_145ac6704 = 0;
}
}   // namespace f4m_142aa4dd0

// @f4 0x142aa4de0
namespace f4m_142aa4de0 {
extern float DAT_145ac66e0;
extern float DAT_142c494e8;
extern float DAT_145ac66ec;

void FUN_142aa4de0()
{
	DAT_145ac66ec = DAT_142c494e8 * DAT_145ac66e0;
}
}   // namespace f4m_142aa4de0

// @f4 0x142aa4e00
namespace f4m_142aa4e00 {
extern float DAT_145ac66e0;
extern float DAT_142c54434;
extern float DAT_145ac670c;

void FUN_142aa4e00()
{
	DAT_145ac670c = DAT_142c54434 * DAT_145ac66e0;
}
}   // namespace f4m_142aa4e00

// @f4 0x142aa4e20
namespace f4m_142aa4e20 {
extern float DAT_1437925d8;
extern float DAT_145ac66e0;

void FUN_142aa4e20()
{
    DAT_145ac66e0 = DAT_1437925d8;
}
}   // namespace f4m_142aa4e20

// @f4 0x142aa4e40
namespace f4m_142aa4e40 {
extern float DAT_145ac66e0;
extern float DAT_142c66a6c;
extern float DAT_145ac6788;

void FUN_142aa4e40()
{
	DAT_145ac6788 = DAT_142c66a6c * DAT_145ac66e0;
}
}   // namespace f4m_142aa4e40

// @f4 0x142aa4e60
namespace f4m_142aa4e60 {
extern float DAT_145ac66e0;
extern float DAT_142c9737c;
extern float DAT_145ac6790;

void FUN_142aa4e60()
{
	DAT_145ac6790 = DAT_142c9737c * DAT_145ac66e0;
}
}   // namespace f4m_142aa4e60

// @f4 0x142aa4e80
namespace f4m_142aa4e80 {
extern float DAT_145ac66e0;
extern float DAT_142c4b1b8;
extern float DAT_145ac678c;

void FUN_142aa4e80()
{
	DAT_145ac678c = DAT_142c4b1b8 * DAT_145ac66e0;
}
}   // namespace f4m_142aa4e80

// @f4 0x142aa4ea0
namespace f4m_142aa4ea0 {
extern float DAT_145ac66e0;
extern float DAT_142c4cd98;
extern float DAT_145ac6708;

void FUN_142aa4ea0()
{
	DAT_145ac6708 = DAT_142c4cd98 * DAT_145ac66e0;
}
}   // namespace f4m_142aa4ea0

// @f4 0x142aa4ec0
namespace f4m_142aa4ec0 {
extern float DAT_143792600;
extern float DAT_143792604;
extern float DAT_143792608;
extern float DAT_143792ba0;
extern float DAT_143792ba4;
extern float DAT_143792ba8;

void FUN_142936bcc(void (*callback)());
void FUN_142bdd0c0();

void FUN_142aa4ec0()
{
    DAT_143792ba0 = DAT_143792600;
    DAT_143792ba4 = DAT_143792604;
    DAT_143792ba8 = DAT_143792608;
    FUN_142936bcc(FUN_142bdd0c0);
}
}   // namespace f4m_142aa4ec0

// @f4 0x142aa4f00
namespace f4m_142aa4f00 {
extern unsigned char DAT_145ac66d8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa4f00()
{
	FUN_1414a5bf0(DAT_145ac66d8, 0);
}
}   // namespace f4m_142aa4f00

// @f4 0x142aa4f10
namespace f4m_142aa4f10 {
class BSFixedString;

extern BSFixedString DAT_145ac67a0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bdd0e0();

// src: The initializer's string literal supplies the name.
void InitializeFXPickNodeFixedString()
{
    FUN_141b41d40(&DAT_145ac67a0, "FXPickNode");
    FUN_142936bcc(FUN_142bdd0e0);
}
}   // namespace f4m_142aa4f10

// @f4 0x142aa4f40
namespace f4m_142aa4f40 {
class BSFixedString;

extern BSFixedString DAT_145ac67b0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bdd0f0();

// src: The initializer's string literal supplies the name.
void InitializeFXPickNodeBlendFixedString()
{
    FUN_141b41d40(&DAT_145ac67b0, "FXPickNodeBlend");
    FUN_142936bcc(FUN_142bdd0f0);
}
}   // namespace f4m_142aa4f40

// @f4 0x142aa4f70
namespace f4m_142aa4f70 {
class BSFixedString;

extern BSFixedString DAT_145ac67b8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bdd100();

// src: The initializer's string literal supplies the name.
void InitializeFXPickNodeBlendWaterFixedString()
{
    FUN_141b41d40(&DAT_145ac67b8, "FXPickNodeBlendWater");
    FUN_142936bcc(FUN_142bdd100);
}
}   // namespace f4m_142aa4f70

// @f4 0x142aa4fa0
namespace f4m_142aa4fa0 {
class BSFixedString;

extern BSFixedString DAT_145ac67a8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bdd110();

// src: The initializer's string literal supplies the name.
void InitializeFXPickEndNodeFixedString()
{
    FUN_141b41d40(&DAT_145ac67a8, "FXPickEndNode");
    FUN_142936bcc(FUN_142bdd110);
}
}   // namespace f4m_142aa4fa0

// @f4 0x142aa4fd0
namespace f4m_142aa4fd0 {
extern __m128 DAT_142d41200;
extern __m128 DAT_145ac6710;

// src: REASONED; Copies the static scalar value.
void FUN_142aa4fd0() {
    DAT_145ac6710 = DAT_142d41200;
}
}   // namespace f4m_142aa4fd0

// @f4 0x142aa4fe0
namespace f4m_142aa4fe0 {
class BSFixedString;

extern BSFixedString DAT_145ac6798;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bdd120();

// src: The initializer's string literal supplies the name.
void InitializeBManualGraphChangeFixedString()
{
    FUN_141b41d40(&DAT_145ac6798, "bManualGraphChange");
    FUN_142936bcc(FUN_142bdd120);
}
}   // namespace f4m_142aa4fe0

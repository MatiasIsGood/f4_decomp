// src/f4staging/f4blk_140ee0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140ee4000
namespace f4m_140ee4000 {
struct BSTEventSinkFirstThirdPersonSwitch_Event;  // BSTEventSink<FirstThirdPersonSwitch::Event>

// BSTArray<BSTEventSink<FirstThirdPersonSwitch::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFirstThirdPersonSwitch_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkFirstThirdPersonSwitch_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkFirstThirdPersonSwitch_Event*));
}
}   // namespace f4m_140ee4000

// @f4 0x140ee4030
namespace f4m_140ee4030 {
struct BSTEventSinkFusionCoreConsumed_Event;  // BSTEventSink<FusionCoreConsumed::Event>

// BSTArray<BSTEventSink<FusionCoreConsumed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreConsumed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkFusionCoreConsumed_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkFusionCoreConsumed_Event*));
}
}   // namespace f4m_140ee4030

// @f4 0x140ee4060
namespace f4m_140ee4060 {
struct BSTEventSinkFusionCoreEjected_Event;  // BSTEventSink<FusionCoreEjected::Event>

// BSTArray<BSTEventSink<FusionCoreEjected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreEjected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkFusionCoreEjected_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkFusionCoreEjected_Event*));
}
}   // namespace f4m_140ee4060

// @f4 0x140ee4090
namespace f4m_140ee4090 {
struct BSTEventSinkHolotapeStateChanged_Event;  // BSTEventSink<HolotapeStateChanged::Event>

// BSTArray<BSTEventSink<HolotapeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHolotapeStateChanged_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHolotapeStateChanged_Event*));
}
}   // namespace f4m_140ee4090

// @f4 0x140ee40c0
namespace f4m_140ee40c0 {
struct BSTEventSinkInvestmentMade_Event;  // BSTEventSink<InvestmentMade::Event>

// BSTArray<BSTEventSink<InvestmentMade::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvestmentMade_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkInvestmentMade_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkInvestmentMade_Event*));
}
}   // namespace f4m_140ee40c0

// @f4 0x140ee40f0
namespace f4m_140ee40f0 {
struct BSTEventSinkItemCrafted_Event;  // BSTEventSink<ItemCrafted::Event>

// BSTArray<BSTEventSink<ItemCrafted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemCrafted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkItemCrafted_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkItemCrafted_Event*));
}
}   // namespace f4m_140ee40f0

// @f4 0x140ee4120
namespace f4m_140ee4120 {
struct BSTEventSinkItemPickpocketed_Event;  // BSTEventSink<ItemPickpocketed::Event>

// BSTArray<BSTEventSink<ItemPickpocketed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemPickpocketed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkItemPickpocketed_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkItemPickpocketed_Event*));
}
}   // namespace f4m_140ee4120

// @f4 0x140ee4150
namespace f4m_140ee4150 {
struct BSTEventSinkItemSteal_Event;  // BSTEventSink<ItemSteal::Event>

// BSTArray<BSTEventSink<ItemSteal::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemSteal_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkItemSteal_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkItemSteal_Event*));
}
}   // namespace f4m_140ee4150

// @f4 0x140ee4180
namespace f4m_140ee4180 {
struct BSTEventSinkJailEscape_Event;  // BSTEventSink<JailEscape::Event>

// BSTArray<BSTEventSink<JailEscape::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailEscape_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkJailEscape_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkJailEscape_Event*));
}
}   // namespace f4m_140ee4180

// @f4 0x140ee41b0
namespace f4m_140ee41b0 {
struct BSTEventSinkJailing_Event;  // BSTEventSink<Jailing::Event>

// BSTArray<BSTEventSink<Jailing::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailing_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkJailing_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkJailing_Event*));
}
}   // namespace f4m_140ee41b0

// @f4 0x140ee41e0
namespace f4m_140ee41e0 {
struct BSTEventSinkJunkItemFound_Event;  // BSTEventSink<JunkItemFound::Event>

// BSTArray<BSTEventSink<JunkItemFound::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJunkItemFound_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkJunkItemFound_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkJunkItemFound_Event*));
}
}   // namespace f4m_140ee41e0

// @f4 0x140ee4210
namespace f4m_140ee4210 {
struct BSTEventSinkLevelIncrease_Event;  // BSTEventSink<LevelIncrease::Event>

// BSTArray<BSTEventSink<LevelIncrease::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLevelIncrease_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLevelIncrease_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkLevelIncrease_Event*));
}
}   // namespace f4m_140ee4210

// @f4 0x140ee4240
namespace f4m_140ee4240 {
struct BSTEventSinkLocationMarkerArrayUpdate_Event;  // BSTEventSink<LocationMarkerArrayUpdate::Event>

// BSTArray<BSTEventSink<LocationMarkerArrayUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkLocationMarkerArrayUpdate_Event*));
}
}   // namespace f4m_140ee4240

// @f4 0x140ee4270
namespace f4m_140ee4270 {
struct BSTEventSinkMineDisarmed_Event;  // BSTEventSink<MineDisarmed::Event>

// BSTArray<BSTEventSink<MineDisarmed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMineDisarmed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMineDisarmed_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMineDisarmed_Event*));
}
}   // namespace f4m_140ee4270

// @f4 0x140ee42a0
namespace f4m_140ee42a0 {
struct BSTEventSinkMysteriousStrangerVisits_Event;  // BSTEventSink<MysteriousStrangerVisits::Event>

// BSTArray<BSTEventSink<MysteriousStrangerVisits::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMysteriousStrangerVisits_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMysteriousStrangerVisits_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMysteriousStrangerVisits_Event*));
}
}   // namespace f4m_140ee42a0

// @f4 0x140ee42d0
namespace f4m_140ee42d0 {
struct BSTEventSinkPlayerActiveEffectChanged_Event;  // BSTEventSink<PlayerActiveEffectChanged::Event>

// BSTArray<BSTEventSink<PlayerActiveEffectChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActiveEffectChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPlayerActiveEffectChanged_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPlayerActiveEffectChanged_Event*));
}
}   // namespace f4m_140ee42d0

// @f4 0x140ee4300
namespace f4m_140ee4300 {
struct BSTEventSinkPlayerAddicted_Event;  // BSTEventSink<PlayerAddicted::Event>

// BSTArray<BSTEventSink<PlayerAddicted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAddicted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPlayerAddicted_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPlayerAddicted_Event*));
}
}   // namespace f4m_140ee4300

// @f4 0x140ee4330
namespace f4m_140ee4330 {
struct BSTEventSinkPlayerCharacterQuestEvent_Event;  // BSTEventSink<PlayerCharacterQuestEvent::Event>

// BSTArray<BSTEventSink<PlayerCharacterQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPlayerCharacterQuestEvent_Event*));
}
}   // namespace f4m_140ee4330

// @f4 0x140ee4360
namespace f4m_140ee4360 {
struct BSTEventSinkPlayerDifficultySettingChanged_Event;  // BSTEventSink<PlayerDifficultySettingChanged::Event>

// BSTArray<BSTEventSink<PlayerDifficultySettingChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPlayerDifficultySettingChanged_Event*));
}
}   // namespace f4m_140ee4360

// @f4 0x140ee4390
namespace f4m_140ee4390 {
struct BSTEventSinkPlayerInDialogueChanged_Event;  // BSTEventSink<PlayerInDialogueChanged::Event>

// BSTArray<BSTEventSink<PlayerInDialogueChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerInDialogueChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPlayerInDialogueChanged_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPlayerInDialogueChanged_Event*));
}
}   // namespace f4m_140ee4390

// @f4 0x140ee43c0
namespace f4m_140ee43c0 {
struct BSTEventSinkPlayerLifeStateChanged_Event;  // BSTEventSink<PlayerLifeStateChanged::Event>

// BSTArray<BSTEventSink<PlayerLifeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerLifeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPlayerLifeStateChanged_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPlayerLifeStateChanged_Event*));
}
}   // namespace f4m_140ee43c0

// @f4 0x140ee43f0
namespace f4m_140ee43f0 {
struct BSTEventSinkPoisonedWeapon_Event;  // BSTEventSink<PoisonedWeapon::Event>

// BSTArray<BSTEventSink<PoisonedWeapon::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPoisonedWeapon_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPoisonedWeapon_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPoisonedWeapon_Event*));
}
}   // namespace f4m_140ee43f0

// @f4 0x140ee4420
namespace f4m_140ee4420 {
struct BSTEventSinkRelationshipChange_Event;  // BSTEventSink<RelationshipChange::Event>

// BSTArray<BSTEventSink<RelationshipChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRelationshipChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRelationshipChange_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkRelationshipChange_Event*));
}
}   // namespace f4m_140ee4420

// @f4 0x140ee4450
namespace f4m_140ee4450 {
struct BSTEventSinkRicochetHit_Event;  // BSTEventSink<RicochetHit::Event>

// BSTArray<BSTEventSink<RicochetHit::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRicochetHit_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRicochetHit_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkRicochetHit_Event*));
}
}   // namespace f4m_140ee4450

// @f4 0x140ee4480
namespace f4m_140ee4480 {
struct BSTEventSinkSandmanKill_Event;  // BSTEventSink<SandmanKill::Event>

// BSTArray<BSTEventSink<SandmanKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSandmanKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkSandmanKill_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkSandmanKill_Event*));
}
}   // namespace f4m_140ee4480

// @f4 0x140ee44b0
namespace f4m_140ee44b0 {
struct BSTEventSinkSpeechChallengeSucceeded_Event;  // BSTEventSink<SpeechChallengeSucceeded::Event>

// BSTArray<BSTEventSink<SpeechChallengeSucceeded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpeechChallengeSucceeded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkSpeechChallengeSucceeded_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkSpeechChallengeSucceeded_Event*));
}
}   // namespace f4m_140ee44b0

// @f4 0x140ee44e0
namespace f4m_140ee44e0 {
struct BSTEventSinkTerminalHacked_Event;  // BSTEventSink<TerminalHacked::Event>

// BSTArray<BSTEventSink<TerminalHacked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalHacked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkTerminalHacked_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkTerminalHacked_Event*));
}
}   // namespace f4m_140ee44e0

// @f4 0x140ee4510
namespace f4m_140ee4510 {
struct BSTEventSinkTravelMarkerStateChange_Event;  // BSTEventSink<TravelMarkerStateChange::Event>

// BSTArray<BSTEventSink<TravelMarkerStateChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTravelMarkerStateChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkTravelMarkerStateChange_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkTravelMarkerStateChange_Event*));
}
}   // namespace f4m_140ee4510

// @f4 0x140ee4540
namespace f4m_140ee4540 {
struct BSTEventSinkWeaponAttack_Event;  // BSTEventSink<WeaponAttack::Event>

// BSTArray<BSTEventSink<WeaponAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkWeaponAttack_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkWeaponAttack_Event*));
}
}   // namespace f4m_140ee4540

// @f4 0x140ee4570
namespace f4m_140ee4570 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8_140ee4570(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x28)->MoveItems(items, dest, source, count, 0x8);
}
}   // namespace f4m_140ee4570

// @f4 0x140ee45b0
namespace f4m_140ee45b0 {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Float;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>) */);
}
}   // namespace f4m_140ee45b0

// @f4 0x140ee45e0
namespace f4m_140ee45e0 {
struct BSTTupleNiPointerNiLightBool;  // BSTTuple<NiPointer<NiLight>,bool>

// BSTArray<BSTTuple<NiPointer<NiLight>,bool>, BSTArrayHeapAllocator>
struct BSTTupleNiPointerNiLightBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleNiPointerNiLightBoolArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSTTuple<NiPointer<NiLight>,bool>) */);
}
}   // namespace f4m_140ee45e0

// @f4 0x140ee4610
namespace f4m_140ee4610 {
extern "C" {
    void FUN_141b10d10(BSTArrayBase* self, void* dest, uint32_t count, uint32_t typeSize, uint32_t moveCount, uint32_t unused);
}

void FUN_140ee4610(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rdx_dest = *(void**)((uint8_t*)param_rcx + 0x8);
    BSTArrayBase* param_rcx_adj = (BSTArrayBase*)((uint8_t*)param_rcx + 0x18);

    FUN_141b10d10(param_rcx_adj, param_rdx_dest, param_rdx, param_r8, param_r9, 0x20);
}
}   // namespace f4m_140ee4610

// @f4 0x140ee4640
namespace f4m_140ee4640 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);


template <class Key, class Value>
class NiTMap;

template <class Key, class Value>
class NiTMapItem {
public:
    NiTMapItem* next;
    Key first;
    Value second;
};

// src: RTTI and modding community, map item allocation.
NiTMapItem<uint32_t, uint8_t>* FUN_140ee4640(NiTMap<uint32_t, uint8_t>*)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return static_cast<NiTMapItem<uint32_t, uint8_t>*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(NiTMapItem<uint32_t, uint8_t>), 0, false));
}
}   // namespace f4m_140ee4640

// @f4 0x140ee4680
namespace f4m_140ee4680 {
// Does nothing (an empty override or callback).
void FUN_140ee4680()
{
}
}   // namespace f4m_140ee4680

// @f4 0x140ee4690
namespace f4m_140ee4690 {
// Does nothing (an empty override or callback).
void FUN_140ee4690()
{
}
}   // namespace f4m_140ee4690

// @f4 0x140ee46a0
namespace f4m_140ee46a0 {
// Does nothing (an empty override or callback).
void FUN_140ee46a0()
{
}
}   // namespace f4m_140ee46a0

// @f4 0x140ee46b0
namespace f4m_140ee46b0 {
// Does nothing (an empty override or callback).
void FUN_140ee46b0()
{
}
}   // namespace f4m_140ee46b0

// @f4 0x140ee46c0
namespace f4m_140ee46c0 {
// Does nothing (an empty override or callback).
void FUN_140ee46c0()
{
}
}   // namespace f4m_140ee46c0

// @f4 0x140ee46d0
namespace f4m_140ee46d0 {
// Does nothing (an empty override or callback).
void FUN_140ee46d0()
{
}
}   // namespace f4m_140ee46d0

// @f4 0x140ee46e0
namespace f4m_140ee46e0 {
// Does nothing (an empty override or callback).
void FUN_140ee46e0()
{
}
}   // namespace f4m_140ee46e0

// @f4 0x140ee46f0
namespace f4m_140ee46f0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ee46f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140ee46f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140ee46f0;
class Unknown140ee46f0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ee46f0 {
public:
    virtual ~UnknownSink140ee46f0();
    virtual int ProcessEvent(const UnknownEvent140ee46f0* event, Unknown140ee46f0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ee46f0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ee46f0*> sinks;
    BSTArray<UnknownSink140ee46f0*> pendingRegisters;
    BSTArray<UnknownSink140ee46f0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140ee46f0(const UnknownEvent140ee46f0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ee46f0::FUN_140ee46f0(const UnknownEvent140ee46f0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140ee46f0

// @f4 0x140ee49f0
namespace f4m_140ee49f0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ee49f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140ee49f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140ee49f0;
class Unknown140ee49f0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ee49f0 {
public:
    virtual ~UnknownSink140ee49f0();
    virtual int ProcessEvent(const UnknownEvent140ee49f0* event, Unknown140ee49f0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ee49f0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ee49f0*> sinks;
    BSTArray<UnknownSink140ee49f0*> pendingRegisters;
    BSTArray<UnknownSink140ee49f0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140ee49f0(const UnknownEvent140ee49f0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ee49f0::FUN_140ee49f0(const UnknownEvent140ee49f0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140ee49f0

// @f4 0x140ee4cf0
namespace f4m_140ee4cf0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ee4cf0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140ee4cf0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140ee4cf0;
class Unknown140ee4cf0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ee4cf0 {
public:
    virtual ~UnknownSink140ee4cf0();
    virtual int ProcessEvent(const UnknownEvent140ee4cf0* event, Unknown140ee4cf0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ee4cf0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ee4cf0*> sinks;
    BSTArray<UnknownSink140ee4cf0*> pendingRegisters;
    BSTArray<UnknownSink140ee4cf0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140ee4cf0(const UnknownEvent140ee4cf0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ee4cf0::FUN_140ee4cf0(const UnknownEvent140ee4cf0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140ee4cf0

// @f4 0x140ee4ff0
namespace f4m_140ee4ff0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ee4ff0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140ee4ff0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140ee4ff0;
class Unknown140ee4ff0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ee4ff0 {
public:
    virtual ~UnknownSink140ee4ff0();
    virtual int ProcessEvent(const UnknownEvent140ee4ff0* event, Unknown140ee4ff0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ee4ff0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ee4ff0*> sinks;
    BSTArray<UnknownSink140ee4ff0*> pendingRegisters;
    BSTArray<UnknownSink140ee4ff0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140ee4ff0(const UnknownEvent140ee4ff0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ee4ff0::FUN_140ee4ff0(const UnknownEvent140ee4ff0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140ee4ff0

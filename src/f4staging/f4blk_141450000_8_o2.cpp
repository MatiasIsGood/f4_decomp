// src/f4staging/f4blk_141450000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1414582f0
namespace f4m_1414582f0 {
struct BGSLocationLoadedEvent;
struct BGSOnPlayerCompanionDismiss;
struct BGSOnPlayerEnterVertibirdEvent;
struct BGSOnPlayerFallLongDistances;
struct BGSOnPlayerFireWeaponEvent;
struct BGSOnPlayerHealTeammateEvent;
struct BGSOnPlayerModArmorWeaponEvent;
struct BGSOnPlayerCreateRobotEvent;
struct BGSOnPlayerModRobotEvent;
struct BGSOnPlayerSwimmingEvent;
struct BGSOnPlayerUseWorkBenchEvent;
struct BGSOnSpeechChallengeAvailable;
namespace PlayerDifficultySettingChanged { struct Event; }
namespace RadioManager { struct PipboyTransmitterDetectionEvent; }
struct TESActiveEffectApplyRemoveEvent;
struct TESActivateEvent;
struct TESActorLocationChangeEvent;
struct TESBookReadEvent;
struct TESCellAttachDetachEvent;
struct TESCellFullyLoadedEvent;
struct TESCombatEvent;
struct TESCommandModeCompleteCommandEvent;
struct TESCommandModeEnterEvent;
struct TESCommandModeExitEvent;
struct TESCommandModeGiveCommandEvent;
struct TESDeathEvent;
struct TESDeferredKillEvent;
struct TESDestructionStageChangedEvent;
struct TESEnterBleedoutEvent;
struct TESEnterSneakingEvent;
struct TESEscortWaitStartEvent;
struct TESEscortWaitStopEvent;
struct TESExitFurnitureEvent;
struct TESFurnitureEvent;
struct TESGrabReleaseEvent;
struct TESConsciousnessEvent;
struct TESLimbCrippleEvent;
struct TESLoadGameEvent;
struct TESLocationClearedEvent;
struct TESLockChangedEvent;
struct TESObjectLoadedEvent;
struct TESObjectREFRTranslationEvent;
struct TESOnPCDialogueTargetEvent;
struct TESOpenCloseEvent;
struct TESPickpocketFailedEvent;
struct TESQuestInitEvent;
struct TESResetEvent;
struct TESSellEvent;
struct TESSpellCastEvent;
struct TESSwitchRaceCompleteEvent;
struct TESTrapHitEvent;
struct TESTriggerEnterEvent;
struct TESTriggerLeaveEvent;
namespace Workshop { struct ItemDestroyedEvent; }
namespace Workshop { struct ItemMovedEvent; }
namespace Workshop { struct ItemPlacedEvent; }
namespace Workshop { struct ItemRepairedEvent; }
namespace Workshop { struct ItemGrabbedEvent; }
namespace Workshop { struct PowerOffEvent; }
namespace Workshop { struct PowerOnEvent; }
struct WorkshopNPCTransferEvent;
namespace Workshop { struct WorkshopModeEvent; }

// Each event has its own sink interface.
template<class Event>
struct BSTEventSink {
    virtual ~BSTEventSink();
};

namespace GameScript {
// src: RTTI for BasicEventHandler and its event sink base classes.
struct BasicEventHandler :
    BSTEventSink<BGSLocationLoadedEvent>,
    BSTEventSink<BGSOnPlayerCompanionDismiss>,
    BSTEventSink<BGSOnPlayerEnterVertibirdEvent>,
    BSTEventSink<BGSOnPlayerFallLongDistances>,
    BSTEventSink<BGSOnPlayerFireWeaponEvent>,
    BSTEventSink<BGSOnPlayerHealTeammateEvent>,
    BSTEventSink<BGSOnPlayerModArmorWeaponEvent>,
    BSTEventSink<BGSOnPlayerCreateRobotEvent>,
    BSTEventSink<BGSOnPlayerModRobotEvent>,
    BSTEventSink<BGSOnPlayerSwimmingEvent>,
    BSTEventSink<BGSOnPlayerUseWorkBenchEvent>,
    BSTEventSink<BGSOnSpeechChallengeAvailable>,
    BSTEventSink<PlayerDifficultySettingChanged::Event>,
    BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>,
    BSTEventSink<TESActiveEffectApplyRemoveEvent>,
    BSTEventSink<TESActivateEvent>,
    BSTEventSink<TESActorLocationChangeEvent>,
    BSTEventSink<TESBookReadEvent>,
    BSTEventSink<TESCellAttachDetachEvent>,
    BSTEventSink<TESCellFullyLoadedEvent>,
    BSTEventSink<TESCombatEvent>,
    BSTEventSink<TESCommandModeCompleteCommandEvent>,
    BSTEventSink<TESCommandModeEnterEvent>,
    BSTEventSink<TESCommandModeExitEvent>,
    BSTEventSink<TESCommandModeGiveCommandEvent>,
    BSTEventSink<TESDeathEvent>,
    BSTEventSink<TESDeferredKillEvent>,
    BSTEventSink<TESDestructionStageChangedEvent>,
    BSTEventSink<TESEnterBleedoutEvent>,
    BSTEventSink<TESEnterSneakingEvent>,
    BSTEventSink<TESEscortWaitStartEvent>,
    BSTEventSink<TESEscortWaitStopEvent>,
    BSTEventSink<TESExitFurnitureEvent>,
    BSTEventSink<TESFurnitureEvent>,
    BSTEventSink<TESGrabReleaseEvent>,
    BSTEventSink<TESConsciousnessEvent>,
    BSTEventSink<TESLimbCrippleEvent>,
    BSTEventSink<TESLoadGameEvent>,
    BSTEventSink<TESLocationClearedEvent>,
    BSTEventSink<TESLockChangedEvent>,
    BSTEventSink<TESObjectLoadedEvent>,
    BSTEventSink<TESObjectREFRTranslationEvent>,
    BSTEventSink<TESOnPCDialogueTargetEvent>,
    BSTEventSink<TESOpenCloseEvent>,
    BSTEventSink<TESPickpocketFailedEvent>,
    BSTEventSink<TESQuestInitEvent>,
    BSTEventSink<TESResetEvent>,
    BSTEventSink<TESSellEvent>,
    BSTEventSink<TESSpellCastEvent>,
    BSTEventSink<TESSwitchRaceCompleteEvent>,
    BSTEventSink<TESTrapHitEvent>,
    BSTEventSink<TESTriggerEnterEvent>,
    BSTEventSink<TESTriggerLeaveEvent>,
    BSTEventSink<Workshop::ItemDestroyedEvent>,
    BSTEventSink<Workshop::ItemMovedEvent>,
    BSTEventSink<Workshop::ItemPlacedEvent>,
    BSTEventSink<Workshop::ItemRepairedEvent>,
    BSTEventSink<Workshop::ItemGrabbedEvent>,
    BSTEventSink<Workshop::PowerOffEvent>,
    BSTEventSink<Workshop::PowerOnEvent>,
    BSTEventSink<WorkshopNPCTransferEvent>,
    BSTEventSink<Workshop::WorkshopModeEvent>
{};
}

void FUN_140cc35e0(BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>* sink);
void FUN_140e96850(BSTEventSink<PlayerDifficultySettingChanged::Event>* sink);
void FUN_140434930(BSTEventSink<TESActivateEvent>* sink);
void FUN_140434b30(BSTEventSink<TESActiveEffectApplyRemoveEvent>* sink);
void FUN_140434c40(BSTEventSink<TESActorLocationChangeEvent>* sink);
void FUN_140434d10(BSTEventSink<TESBookReadEvent>* sink);
void FUN_140434e10(BSTEventSink<TESCellAttachDetachEvent>* sink);
void FUN_140434f00(BSTEventSink<TESCellFullyLoadedEvent>* sink);
void FUN_140435050(BSTEventSink<TESCombatEvent>* sink);
void FUN_140435150(BSTEventSink<TESCommandModeCompleteCommandEvent>* sink);
void FUN_140435250(BSTEventSink<TESCommandModeEnterEvent>* sink);
void FUN_140435310(BSTEventSink<TESCommandModeExitEvent>* sink);
void FUN_1404353d0(BSTEventSink<TESCommandModeGiveCommandEvent>* sink);
void FUN_140435710(BSTEventSink<TESDeathEvent>* sink);
void FUN_140435610(BSTEventSink<TESDeferredKillEvent>* sink);
void FUN_1404358b0(BSTEventSink<TESDestructionStageChangedEvent>* sink);
void FUN_140435980(BSTEventSink<TESEnterBleedoutEvent>* sink);
void FUN_140435a40(BSTEventSink<TESEnterSneakingEvent>* sink);
void FUN_140435b00(BSTEventSink<TESEscortWaitStartEvent>* sink);
void FUN_140435bc0(BSTEventSink<TESEscortWaitStopEvent>* sink);
void FUN_140435e80(BSTEventSink<TESFurnitureEvent>* sink);
void FUN_140435f80(BSTEventSink<TESGrabReleaseEvent>* sink);
void FUN_140438170(BSTEventSink<TESConsciousnessEvent>* sink);
void FUN_140438270(BSTEventSink<TESLimbCrippleEvent>* sink);
void FUN_1404367d0(BSTEventSink<TESLoadGameEvent>* sink);
void FUN_140436680(BSTEventSink<TESLocationClearedEvent>* sink);
void FUN_140435580(BSTEventSink<BGSLocationLoadedEvent>* sink);
void FUN_140436710(BSTEventSink<TESLockChangedEvent>* sink);
void FUN_140436a70(BSTEventSink<TESObjectLoadedEvent>* sink);
void FUN_140438430(BSTEventSink<TESOnPCDialogueTargetEvent>* sink);
void FUN_140438670(BSTEventSink<BGSOnPlayerCompanionDismiss>* sink);
void FUN_140438850(BSTEventSink<BGSOnPlayerCreateRobotEvent>* sink);
void FUN_140438b00(BSTEventSink<BGSOnPlayerEnterVertibirdEvent>* sink);
void FUN_140438730(BSTEventSink<BGSOnPlayerFallLongDistances>* sink);
void FUN_1404389e0(BSTEventSink<BGSOnPlayerFireWeaponEvent>* sink);
void FUN_1404385b0(BSTEventSink<BGSOnPlayerHealTeammateEvent>* sink);
void FUN_1404387c0(BSTEventSink<BGSOnPlayerModArmorWeaponEvent>* sink);
void FUN_140438910(BSTEventSink<BGSOnPlayerModRobotEvent>* sink);
void FUN_140438a70(BSTEventSink<BGSOnPlayerSwimmingEvent>* sink);
void FUN_140438bc0(BSTEventSink<BGSOnPlayerUseWorkBenchEvent>* sink);
void FUN_140438c80(BSTEventSink<BGSOnSpeechChallengeAvailable>* sink);
void FUN_140436b00(BSTEventSink<TESOpenCloseEvent>* sink);
void FUN_140436de0(BSTEventSink<TESPickpocketFailedEvent>* sink);
void FUN_140436ea0(BSTEventSink<TESQuestInitEvent>* sink);
void FUN_140437110(BSTEventSink<TESResetEvent>* sink);
void FUN_1404374c0(BSTEventSink<TESSellEvent>* sink);
void FUN_140437780(BSTEventSink<TESSpellCastEvent>* sink);
void FUN_1404380b0(BSTEventSink<TESSwitchRaceCompleteEvent>* sink);
void FUN_1404379f0(BSTEventSink<TESObjectREFRTranslationEvent>* sink);
void FUN_140437ab0(BSTEventSink<TESTrapHitEvent>* sink);
void FUN_140437cf0(BSTEventSink<TESTriggerEnterEvent>* sink);
void FUN_140437df0(BSTEventSink<TESTriggerLeaveEvent>* sink);
void FUN_1401f3ec0(BSTEventSink<Workshop::ItemDestroyedEvent>* sink);
void FUN_1401f3f20(BSTEventSink<Workshop::ItemMovedEvent>* sink);
void FUN_1401f3e00(BSTEventSink<Workshop::ItemPlacedEvent>* sink);
void FUN_1401f3e60(BSTEventSink<Workshop::ItemRepairedEvent>* sink);
void FUN_1401f3f80(BSTEventSink<Workshop::ItemGrabbedEvent>* sink);
void FUN_1401f4040(BSTEventSink<Workshop::PowerOffEvent>* sink);
void FUN_1401f3fe0(BSTEventSink<Workshop::PowerOnEvent>* sink);
void FUN_1401f41c0(BSTEventSink<Workshop::WorkshopModeEvent>* sink);
void FUN_1404364f0(BSTEventSink<WorkshopNPCTransferEvent>* sink);
void FUN_140434a30(BSTEventSink<TESExitFurnitureEvent>* sink);

// Unregisters the script handler with the individual game event sources.
void FUN_1414582f0(GameScript::BasicEventHandler* handler)
{
    FUN_140cc35e0(handler); // RadioManager::PipboyTransmitterDetectionEvent
    FUN_140e96850(handler); // PlayerDifficultySettingChanged::Event
    FUN_140434930(handler); // TESActivateEvent
    FUN_140434b30(handler); // TESActiveEffectApplyRemoveEvent
    FUN_140434c40(handler); // TESActorLocationChangeEvent
    FUN_140434d10(handler); // TESBookReadEvent
    FUN_140434e10(handler); // TESCellAttachDetachEvent
    FUN_140434f00(handler); // TESCellFullyLoadedEvent
    FUN_140435050(handler); // TESCombatEvent
    FUN_140435150(handler); // TESCommandModeCompleteCommandEvent
    FUN_140435250(handler); // TESCommandModeEnterEvent
    FUN_140435310(handler); // TESCommandModeExitEvent
    FUN_1404353d0(handler); // TESCommandModeGiveCommandEvent
    FUN_140435710(handler); // TESDeathEvent
    FUN_140435610(handler); // TESDeferredKillEvent
    FUN_1404358b0(handler); // TESDestructionStageChangedEvent
    FUN_140435980(handler); // TESEnterBleedoutEvent
    FUN_140435a40(handler); // TESEnterSneakingEvent
    FUN_140435b00(handler); // TESEscortWaitStartEvent
    FUN_140435bc0(handler); // TESEscortWaitStopEvent
    FUN_140435e80(handler); // TESFurnitureEvent
    FUN_140435f80(handler); // TESGrabReleaseEvent
    FUN_140438170(handler); // TESConsciousnessEvent
    FUN_140438270(handler); // TESLimbCrippleEvent
    FUN_1404367d0(handler); // TESLoadGameEvent
    FUN_140436680(handler); // TESLocationClearedEvent
    FUN_140435580(handler); // BGSLocationLoadedEvent
    FUN_140436710(handler); // TESLockChangedEvent
    FUN_140436a70(handler); // TESObjectLoadedEvent
    FUN_140438430(handler); // TESOnPCDialogueTargetEvent
    FUN_140438670(handler); // BGSOnPlayerCompanionDismiss
    FUN_140438850(handler); // BGSOnPlayerCreateRobotEvent
    FUN_140438b00(handler); // BGSOnPlayerEnterVertibirdEvent
    FUN_140438730(handler); // BGSOnPlayerFallLongDistances
    FUN_1404389e0(handler); // BGSOnPlayerFireWeaponEvent
    FUN_1404385b0(handler); // BGSOnPlayerHealTeammateEvent
    FUN_1404387c0(handler); // BGSOnPlayerModArmorWeaponEvent
    FUN_140438910(handler); // BGSOnPlayerModRobotEvent
    FUN_140438a70(handler); // BGSOnPlayerSwimmingEvent
    FUN_140438bc0(handler); // BGSOnPlayerUseWorkBenchEvent
    FUN_140438c80(handler); // BGSOnSpeechChallengeAvailable
    FUN_140436b00(handler); // TESOpenCloseEvent
    FUN_140436de0(handler); // TESPickpocketFailedEvent
    FUN_140436ea0(handler); // TESQuestInitEvent
    FUN_140437110(handler); // TESResetEvent
    FUN_1404374c0(handler); // TESSellEvent
    FUN_140437780(handler); // TESSpellCastEvent
    FUN_1404380b0(handler); // TESSwitchRaceCompleteEvent
    FUN_1404379f0(handler); // TESObjectREFRTranslationEvent
    FUN_140437ab0(handler); // TESTrapHitEvent
    FUN_140437cf0(handler); // TESTriggerEnterEvent
    FUN_140437df0(handler); // TESTriggerLeaveEvent
    FUN_1401f3ec0(handler); // Workshop::ItemDestroyedEvent
    FUN_1401f3f20(handler); // Workshop::ItemMovedEvent
    FUN_1401f3e00(handler); // Workshop::ItemPlacedEvent
    FUN_1401f3e60(handler); // Workshop::ItemRepairedEvent
    FUN_1401f3f80(handler); // Workshop::ItemGrabbedEvent
    FUN_1401f4040(handler); // Workshop::PowerOffEvent
    FUN_1401f3fe0(handler); // Workshop::PowerOnEvent
    FUN_1401f41c0(handler); // Workshop::WorkshopModeEvent
    FUN_1404364f0(handler); // WorkshopNPCTransferEvent
    FUN_140434a30(handler); // TESExitFurnitureEvent
}
}   // namespace f4m_1414582f0

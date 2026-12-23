// src/f4staging/f4blk_140450000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140451050
namespace f4m_140451050 {
struct BSTEventSinkBGSOnPlayerCompanionDismiss;  // BSTEventSink<BGSOnPlayerCompanionDismiss>

// BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCompanionDismissPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451050(BSTEventSinkBGSOnPlayerCompanionDismiss* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSOnPlayerCompanionDismissPtrArray::FUN_140451050(BSTEventSinkBGSOnPlayerCompanionDismiss* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSOnPlayerCompanionDismiss*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSOnPlayerCompanionDismiss**>(data)[index]) BSTEventSinkBGSOnPlayerCompanionDismiss*(item);
    }
    return index;
}
}   // namespace f4m_140451050

// @f4 0x1404510b0
namespace f4m_1404510b0 {
struct BSTEventSinkBGSOnPlayerCreateRobotEvent;  // BSTEventSink<BGSOnPlayerCreateRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404510b0(BSTEventSinkBGSOnPlayerCreateRobotEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray::FUN_1404510b0(BSTEventSinkBGSOnPlayerCreateRobotEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSOnPlayerCreateRobotEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSOnPlayerCreateRobotEvent**>(data)[index]) BSTEventSinkBGSOnPlayerCreateRobotEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404510b0

// @f4 0x140451110
namespace f4m_140451110 {
struct BSTEventSinkBGSOnPlayerEnterVertibirdEvent;  // BSTEventSink<BGSOnPlayerEnterVertibirdEvent>

// BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451110(BSTEventSinkBGSOnPlayerEnterVertibirdEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray::FUN_140451110(BSTEventSinkBGSOnPlayerEnterVertibirdEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSOnPlayerEnterVertibirdEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSOnPlayerEnterVertibirdEvent**>(data)[index]) BSTEventSinkBGSOnPlayerEnterVertibirdEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451110

// @f4 0x140451170
namespace f4m_140451170 {
struct BSTEventSinkBGSOnPlayerFallLongDistances;  // BSTEventSink<BGSOnPlayerFallLongDistances>

// BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451170(BSTEventSinkBGSOnPlayerFallLongDistances* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray::FUN_140451170(BSTEventSinkBGSOnPlayerFallLongDistances* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSOnPlayerFallLongDistances*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSOnPlayerFallLongDistances**>(data)[index]) BSTEventSinkBGSOnPlayerFallLongDistances*(item);
    }
    return index;
}
}   // namespace f4m_140451170

// @f4 0x1404511d0
namespace f4m_1404511d0 {
struct BSTEventSinkBGSOnPlayerFireWeaponEvent;  // BSTEventSink<BGSOnPlayerFireWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404511d0(BSTEventSinkBGSOnPlayerFireWeaponEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray::FUN_1404511d0(BSTEventSinkBGSOnPlayerFireWeaponEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSOnPlayerFireWeaponEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSOnPlayerFireWeaponEvent**>(data)[index]) BSTEventSinkBGSOnPlayerFireWeaponEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404511d0

// @f4 0x140451230
namespace f4m_140451230 {
struct BSTEventSinkBGSOnPlayerHealTeammateEvent;  // BSTEventSink<BGSOnPlayerHealTeammateEvent>

// BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451230(BSTEventSinkBGSOnPlayerHealTeammateEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray::FUN_140451230(BSTEventSinkBGSOnPlayerHealTeammateEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSOnPlayerHealTeammateEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSOnPlayerHealTeammateEvent**>(data)[index]) BSTEventSinkBGSOnPlayerHealTeammateEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451230

// @f4 0x140451290
namespace f4m_140451290 {
struct BSTEventSinkBGSOnPlayerModArmorWeaponEvent;  // BSTEventSink<BGSOnPlayerModArmorWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451290(BSTEventSinkBGSOnPlayerModArmorWeaponEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray::FUN_140451290(BSTEventSinkBGSOnPlayerModArmorWeaponEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSOnPlayerModArmorWeaponEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSOnPlayerModArmorWeaponEvent**>(data)[index]) BSTEventSinkBGSOnPlayerModArmorWeaponEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451290

// @f4 0x1404512f0
namespace f4m_1404512f0 {
struct BSTEventSinkBGSOnPlayerModRobotEvent;  // BSTEventSink<BGSOnPlayerModRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404512f0(BSTEventSinkBGSOnPlayerModRobotEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSOnPlayerModRobotEventPtrArray::FUN_1404512f0(BSTEventSinkBGSOnPlayerModRobotEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSOnPlayerModRobotEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSOnPlayerModRobotEvent**>(data)[index]) BSTEventSinkBGSOnPlayerModRobotEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404512f0

// @f4 0x140451350
namespace f4m_140451350 {
struct BSTEventSinkBGSOnPlayerSwimmingEvent;  // BSTEventSink<BGSOnPlayerSwimmingEvent>

// BSTArray<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerSwimmingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451350(BSTEventSinkBGSOnPlayerSwimmingEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSOnPlayerSwimmingEventPtrArray::FUN_140451350(BSTEventSinkBGSOnPlayerSwimmingEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSOnPlayerSwimmingEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSOnPlayerSwimmingEvent**>(data)[index]) BSTEventSinkBGSOnPlayerSwimmingEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451350

// @f4 0x1404513b0
namespace f4m_1404513b0 {
struct BSTEventSinkBGSOnPlayerUseWorkBenchEvent;  // BSTEventSink<BGSOnPlayerUseWorkBenchEvent>

// BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404513b0(BSTEventSinkBGSOnPlayerUseWorkBenchEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray::FUN_1404513b0(BSTEventSinkBGSOnPlayerUseWorkBenchEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSOnPlayerUseWorkBenchEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSOnPlayerUseWorkBenchEvent**>(data)[index]) BSTEventSinkBGSOnPlayerUseWorkBenchEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404513b0

// @f4 0x140451410
namespace f4m_140451410 {
struct BSTEventSinkBGSOnSpeechChallengeAvailable;  // BSTEventSink<BGSOnSpeechChallengeAvailable>

// BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451410(BSTEventSinkBGSOnSpeechChallengeAvailable* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray::FUN_140451410(BSTEventSinkBGSOnSpeechChallengeAvailable* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSOnSpeechChallengeAvailable*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSOnSpeechChallengeAvailable**>(data)[index]) BSTEventSinkBGSOnSpeechChallengeAvailable*(item);
    }
    return index;
}
}   // namespace f4m_140451410

// @f4 0x140451470
namespace f4m_140451470 {
struct BSTEventSinkBGSRadiationDamageEvent;  // BSTEventSink<BGSRadiationDamageEvent>

// BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSRadiationDamageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451470(BSTEventSinkBGSRadiationDamageEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSRadiationDamageEventPtrArray::FUN_140451470(BSTEventSinkBGSRadiationDamageEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSRadiationDamageEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSRadiationDamageEvent**>(data)[index]) BSTEventSinkBGSRadiationDamageEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451470

// @f4 0x1404514d0
namespace f4m_1404514d0 {
struct BSTEventSinkHolotapeChatterEvent;  // BSTEventSink<HolotapeChatterEvent>

// BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeChatterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404514d0(BSTEventSinkHolotapeChatterEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkHolotapeChatterEventPtrArray::FUN_1404514d0(BSTEventSinkHolotapeChatterEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkHolotapeChatterEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkHolotapeChatterEvent**>(data)[index]) BSTEventSinkHolotapeChatterEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404514d0

// @f4 0x140451530
namespace f4m_140451530 {
struct BSTEventSinkHolotapePlayEvent;  // BSTEventSink<HolotapePlayEvent>

// BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapePlayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451530(BSTEventSinkHolotapePlayEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkHolotapePlayEventPtrArray::FUN_140451530(BSTEventSinkHolotapePlayEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkHolotapePlayEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkHolotapePlayEvent**>(data)[index]) BSTEventSinkHolotapePlayEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451530

// @f4 0x140451590
namespace f4m_140451590 {
struct BSTEventSinkTESActivateEvent;  // BSTEventSink<TESActivateEvent>

// BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActivateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451590(BSTEventSinkTESActivateEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESActivateEventPtrArray::FUN_140451590(BSTEventSinkTESActivateEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESActivateEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESActivateEvent**>(data)[index]) BSTEventSinkTESActivateEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451590

// @f4 0x1404515f0
namespace f4m_1404515f0 {
struct BSTEventSinkTESActiveEffectApplyRemoveEvent;  // BSTEventSink<TESActiveEffectApplyRemoveEvent>

// BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404515f0(BSTEventSinkTESActiveEffectApplyRemoveEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray::FUN_1404515f0(BSTEventSinkTESActiveEffectApplyRemoveEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESActiveEffectApplyRemoveEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESActiveEffectApplyRemoveEvent**>(data)[index]) BSTEventSinkTESActiveEffectApplyRemoveEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404515f0

// @f4 0x140451650
namespace f4m_140451650 {
struct BSTEventSinkTESActorLocationChangeEvent;  // BSTEventSink<TESActorLocationChangeEvent>

// BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActorLocationChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451650(BSTEventSinkTESActorLocationChangeEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESActorLocationChangeEventPtrArray::FUN_140451650(BSTEventSinkTESActorLocationChangeEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESActorLocationChangeEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESActorLocationChangeEvent**>(data)[index]) BSTEventSinkTESActorLocationChangeEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451650

// @f4 0x1404516b0
namespace f4m_1404516b0 {
struct BSTEventSinkTESBookReadEvent;  // BSTEventSink<TESBookReadEvent>

// BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESBookReadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404516b0(BSTEventSinkTESBookReadEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESBookReadEventPtrArray::FUN_1404516b0(BSTEventSinkTESBookReadEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESBookReadEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESBookReadEvent**>(data)[index]) BSTEventSinkTESBookReadEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404516b0

// @f4 0x140451710
namespace f4m_140451710 {
struct BSTEventSinkTESCellAttachDetachEvent;  // BSTEventSink<TESCellAttachDetachEvent>

// BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451710(BSTEventSinkTESCellAttachDetachEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESCellAttachDetachEventPtrArray::FUN_140451710(BSTEventSinkTESCellAttachDetachEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESCellAttachDetachEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESCellAttachDetachEvent**>(data)[index]) BSTEventSinkTESCellAttachDetachEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451710

// @f4 0x140451770
namespace f4m_140451770 {
struct BSTEventSinkTESCellFullyLoadedEvent;  // BSTEventSink<TESCellFullyLoadedEvent>

// BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellFullyLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451770(BSTEventSinkTESCellFullyLoadedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESCellFullyLoadedEventPtrArray::FUN_140451770(BSTEventSinkTESCellFullyLoadedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESCellFullyLoadedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESCellFullyLoadedEvent**>(data)[index]) BSTEventSinkTESCellFullyLoadedEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451770

// @f4 0x1404517d0
namespace f4m_1404517d0 {
struct BSTEventSinkTESCellReadyToApplyDecalsEvent;  // BSTEventSink<TESCellReadyToApplyDecalsEvent>

// BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404517d0(BSTEventSinkTESCellReadyToApplyDecalsEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray::FUN_1404517d0(BSTEventSinkTESCellReadyToApplyDecalsEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESCellReadyToApplyDecalsEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESCellReadyToApplyDecalsEvent**>(data)[index]) BSTEventSinkTESCellReadyToApplyDecalsEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404517d0

// @f4 0x140451830
namespace f4m_140451830 {
struct BSTEventSinkTESCombatEvent;  // BSTEventSink<TESCombatEvent>

// BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCombatEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451830(BSTEventSinkTESCombatEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESCombatEventPtrArray::FUN_140451830(BSTEventSinkTESCombatEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESCombatEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESCombatEvent**>(data)[index]) BSTEventSinkTESCombatEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451830

// @f4 0x140451890
namespace f4m_140451890 {
struct BSTEventSinkTESCommandModeCompleteCommandEvent;  // BSTEventSink<TESCommandModeCompleteCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeCompleteCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451890(BSTEventSinkTESCommandModeCompleteCommandEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESCommandModeCompleteCommandEventPtrArray::FUN_140451890(BSTEventSinkTESCommandModeCompleteCommandEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESCommandModeCompleteCommandEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESCommandModeCompleteCommandEvent**>(data)[index]) BSTEventSinkTESCommandModeCompleteCommandEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451890

// @f4 0x1404518f0
namespace f4m_1404518f0 {
struct BSTEventSinkTESCommandModeEnterEvent;  // BSTEventSink<TESCommandModeEnterEvent>

// BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404518f0(BSTEventSinkTESCommandModeEnterEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESCommandModeEnterEventPtrArray::FUN_1404518f0(BSTEventSinkTESCommandModeEnterEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESCommandModeEnterEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESCommandModeEnterEvent**>(data)[index]) BSTEventSinkTESCommandModeEnterEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404518f0

// @f4 0x140451950
namespace f4m_140451950 {
struct BSTEventSinkTESCommandModeExitEvent;  // BSTEventSink<TESCommandModeExitEvent>

// BSTArray<BSTEventSink<TESCommandModeExitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeExitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451950(BSTEventSinkTESCommandModeExitEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESCommandModeExitEventPtrArray::FUN_140451950(BSTEventSinkTESCommandModeExitEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESCommandModeExitEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESCommandModeExitEvent**>(data)[index]) BSTEventSinkTESCommandModeExitEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451950

// @f4 0x1404519b0
namespace f4m_1404519b0 {
struct BSTEventSinkTESCommandModeGiveCommandEvent;  // BSTEventSink<TESCommandModeGiveCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeGiveCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404519b0(BSTEventSinkTESCommandModeGiveCommandEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESCommandModeGiveCommandEventPtrArray::FUN_1404519b0(BSTEventSinkTESCommandModeGiveCommandEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESCommandModeGiveCommandEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESCommandModeGiveCommandEvent**>(data)[index]) BSTEventSinkTESCommandModeGiveCommandEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404519b0

// @f4 0x140451a10
namespace f4m_140451a10 {
struct BSTEventSinkTESConsciousnessEvent;  // BSTEventSink<TESConsciousnessEvent>

// BSTArray<BSTEventSink<TESConsciousnessEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESConsciousnessEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451a10(BSTEventSinkTESConsciousnessEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESConsciousnessEventPtrArray::FUN_140451a10(BSTEventSinkTESConsciousnessEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESConsciousnessEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESConsciousnessEvent**>(data)[index]) BSTEventSinkTESConsciousnessEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451a10

// @f4 0x140451a70
namespace f4m_140451a70 {
struct BSTEventSinkTESContainerChangedEvent;  // BSTEventSink<TESContainerChangedEvent>

// BSTArray<BSTEventSink<TESContainerChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESContainerChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451a70(BSTEventSinkTESContainerChangedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESContainerChangedEventPtrArray::FUN_140451a70(BSTEventSinkTESContainerChangedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESContainerChangedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESContainerChangedEvent**>(data)[index]) BSTEventSinkTESContainerChangedEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451a70

// @f4 0x140451ad0
namespace f4m_140451ad0 {
struct BSTEventSinkTESDeathEvent;  // BSTEventSink<TESDeathEvent>

// BSTArray<BSTEventSink<TESDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451ad0(BSTEventSinkTESDeathEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESDeathEventPtrArray::FUN_140451ad0(BSTEventSinkTESDeathEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESDeathEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESDeathEvent**>(data)[index]) BSTEventSinkTESDeathEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451ad0

// @f4 0x140451b30
namespace f4m_140451b30 {
struct BSTEventSinkTESDeferredKillEvent;  // BSTEventSink<TESDeferredKillEvent>

// BSTArray<BSTEventSink<TESDeferredKillEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeferredKillEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451b30(BSTEventSinkTESDeferredKillEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESDeferredKillEventPtrArray::FUN_140451b30(BSTEventSinkTESDeferredKillEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESDeferredKillEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESDeferredKillEvent**>(data)[index]) BSTEventSinkTESDeferredKillEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451b30

// @f4 0x140451b90
namespace f4m_140451b90 {
struct BSTEventSinkTESDestructionStageChangedEvent;  // BSTEventSink<TESDestructionStageChangedEvent>

// BSTArray<BSTEventSink<TESDestructionStageChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDestructionStageChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451b90(BSTEventSinkTESDestructionStageChangedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESDestructionStageChangedEventPtrArray::FUN_140451b90(BSTEventSinkTESDestructionStageChangedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESDestructionStageChangedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESDestructionStageChangedEvent**>(data)[index]) BSTEventSinkTESDestructionStageChangedEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451b90

// @f4 0x140451bf0
namespace f4m_140451bf0 {
struct BSTEventSinkTESEnterBleedoutEvent;  // BSTEventSink<TESEnterBleedoutEvent>

// BSTArray<BSTEventSink<TESEnterBleedoutEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterBleedoutEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451bf0(BSTEventSinkTESEnterBleedoutEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESEnterBleedoutEventPtrArray::FUN_140451bf0(BSTEventSinkTESEnterBleedoutEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESEnterBleedoutEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESEnterBleedoutEvent**>(data)[index]) BSTEventSinkTESEnterBleedoutEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451bf0

// @f4 0x140451c50
namespace f4m_140451c50 {
struct BSTEventSinkTESEnterSneakingEvent;  // BSTEventSink<TESEnterSneakingEvent>

// BSTArray<BSTEventSink<TESEnterSneakingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterSneakingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451c50(BSTEventSinkTESEnterSneakingEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESEnterSneakingEventPtrArray::FUN_140451c50(BSTEventSinkTESEnterSneakingEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESEnterSneakingEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESEnterSneakingEvent**>(data)[index]) BSTEventSinkTESEnterSneakingEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451c50

// @f4 0x140451cb0
namespace f4m_140451cb0 {
struct BSTEventSinkTESEquipEvent;  // BSTEventSink<TESEquipEvent>

// BSTArray<BSTEventSink<TESEquipEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEquipEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451cb0(BSTEventSinkTESEquipEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESEquipEventPtrArray::FUN_140451cb0(BSTEventSinkTESEquipEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESEquipEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESEquipEvent**>(data)[index]) BSTEventSinkTESEquipEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451cb0

// @f4 0x140451d10
namespace f4m_140451d10 {
struct BSTEventSinkTESEscortWaitStartEvent;  // BSTEventSink<TESEscortWaitStartEvent>

// BSTArray<BSTEventSink<TESEscortWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451d10(BSTEventSinkTESEscortWaitStartEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESEscortWaitStartEventPtrArray::FUN_140451d10(BSTEventSinkTESEscortWaitStartEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESEscortWaitStartEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESEscortWaitStartEvent**>(data)[index]) BSTEventSinkTESEscortWaitStartEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451d10

// @f4 0x140451d70
namespace f4m_140451d70 {
struct BSTEventSinkTESEscortWaitStopEvent;  // BSTEventSink<TESEscortWaitStopEvent>

// BSTArray<BSTEventSink<TESEscortWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451d70(BSTEventSinkTESEscortWaitStopEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESEscortWaitStopEventPtrArray::FUN_140451d70(BSTEventSinkTESEscortWaitStopEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESEscortWaitStopEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESEscortWaitStopEvent**>(data)[index]) BSTEventSinkTESEscortWaitStopEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451d70

// @f4 0x140451dd0
namespace f4m_140451dd0 {
struct BSTEventSinkTESExitFurnitureEvent;  // BSTEventSink<TESExitFurnitureEvent>

// BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESExitFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451dd0(BSTEventSinkTESExitFurnitureEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESExitFurnitureEventPtrArray::FUN_140451dd0(BSTEventSinkTESExitFurnitureEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESExitFurnitureEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESExitFurnitureEvent**>(data)[index]) BSTEventSinkTESExitFurnitureEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451dd0

// @f4 0x140451e30
namespace f4m_140451e30 {
struct BSTEventSinkTESFormDeleteEvent;  // BSTEventSink<TESFormDeleteEvent>

// BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormDeleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451e30(BSTEventSinkTESFormDeleteEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESFormDeleteEventPtrArray::FUN_140451e30(BSTEventSinkTESFormDeleteEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESFormDeleteEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESFormDeleteEvent**>(data)[index]) BSTEventSinkTESFormDeleteEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451e30

// @f4 0x140451e90
namespace f4m_140451e90 {
struct BSTEventSinkTESFormIDRemapEvent;  // BSTEventSink<TESFormIDRemapEvent>

// BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormIDRemapEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451e90(BSTEventSinkTESFormIDRemapEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESFormIDRemapEventPtrArray::FUN_140451e90(BSTEventSinkTESFormIDRemapEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESFormIDRemapEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESFormIDRemapEvent**>(data)[index]) BSTEventSinkTESFormIDRemapEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451e90

// @f4 0x140451ef0
namespace f4m_140451ef0 {
struct BSTEventSinkTESFurnitureEvent;  // BSTEventSink<TESFurnitureEvent>

// BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451ef0(BSTEventSinkTESFurnitureEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESFurnitureEventPtrArray::FUN_140451ef0(BSTEventSinkTESFurnitureEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESFurnitureEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESFurnitureEvent**>(data)[index]) BSTEventSinkTESFurnitureEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451ef0

// @f4 0x140451f50
namespace f4m_140451f50 {
struct BSTEventSinkTESGrabReleaseEvent;  // BSTEventSink<TESGrabReleaseEvent>

// BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESGrabReleaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451f50(BSTEventSinkTESGrabReleaseEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESGrabReleaseEventPtrArray::FUN_140451f50(BSTEventSinkTESGrabReleaseEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESGrabReleaseEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESGrabReleaseEvent**>(data)[index]) BSTEventSinkTESGrabReleaseEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451f50

// @f4 0x140451fb0
namespace f4m_140451fb0 {
struct BSTEventSinkTESInitScriptEvent;  // BSTEventSink<TESInitScriptEvent>

// BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESInitScriptEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140451fb0(BSTEventSinkTESInitScriptEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESInitScriptEventPtrArray::FUN_140451fb0(BSTEventSinkTESInitScriptEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESInitScriptEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESInitScriptEvent**>(data)[index]) BSTEventSinkTESInitScriptEvent*(item);
    }
    return index;
}
}   // namespace f4m_140451fb0

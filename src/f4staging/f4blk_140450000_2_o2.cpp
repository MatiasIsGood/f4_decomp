// src/f4staging/f4blk_140450000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140452010
namespace f4m_140452010 {
struct BSTEventSinkTESLimbCrippleEvent;  // BSTEventSink<TESLimbCrippleEvent>

// BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLimbCrippleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452010(BSTEventSinkTESLimbCrippleEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESLimbCrippleEventPtrArray::FUN_140452010(BSTEventSinkTESLimbCrippleEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESLimbCrippleEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESLimbCrippleEvent**>(data)[index]) BSTEventSinkTESLimbCrippleEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452010

// @f4 0x140452070
namespace f4m_140452070 {
struct BSTEventSinkTESLoadGameEvent;  // BSTEventSink<TESLoadGameEvent>

// BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452070(BSTEventSinkTESLoadGameEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESLoadGameEventPtrArray::FUN_140452070(BSTEventSinkTESLoadGameEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESLoadGameEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESLoadGameEvent**>(data)[index]) BSTEventSinkTESLoadGameEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452070

// @f4 0x1404520d0
namespace f4m_1404520d0 {
struct BSTEventSinkTESLocationClearedEvent;  // BSTEventSink<TESLocationClearedEvent>

// BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLocationClearedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404520d0(BSTEventSinkTESLocationClearedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESLocationClearedEventPtrArray::FUN_1404520d0(BSTEventSinkTESLocationClearedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESLocationClearedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESLocationClearedEvent**>(data)[index]) BSTEventSinkTESLocationClearedEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404520d0

// @f4 0x140452130
namespace f4m_140452130 {
struct BSTEventSinkTESLockChangedEvent;  // BSTEventSink<TESLockChangedEvent>

// BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLockChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452130(BSTEventSinkTESLockChangedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESLockChangedEventPtrArray::FUN_140452130(BSTEventSinkTESLockChangedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESLockChangedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESLockChangedEvent**>(data)[index]) BSTEventSinkTESLockChangedEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452130

// @f4 0x140452190
namespace f4m_140452190 {
struct BSTEventSinkTESMagicEffectApplyEvent;  // BSTEventSink<TESMagicEffectApplyEvent>

// BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicEffectApplyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452190(BSTEventSinkTESMagicEffectApplyEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESMagicEffectApplyEventPtrArray::FUN_140452190(BSTEventSinkTESMagicEffectApplyEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESMagicEffectApplyEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESMagicEffectApplyEvent**>(data)[index]) BSTEventSinkTESMagicEffectApplyEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452190

// @f4 0x1404521f0
namespace f4m_1404521f0 {
struct BSTEventSinkTESMagicWardHitEvent;  // BSTEventSink<TESMagicWardHitEvent>

// BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicWardHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404521f0(BSTEventSinkTESMagicWardHitEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESMagicWardHitEventPtrArray::FUN_1404521f0(BSTEventSinkTESMagicWardHitEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESMagicWardHitEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESMagicWardHitEvent**>(data)[index]) BSTEventSinkTESMagicWardHitEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404521f0

// @f4 0x140452250
namespace f4m_140452250 {
struct BSTEventSinkTESObjectLoadedEvent;  // BSTEventSink<TESObjectLoadedEvent>

// BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452250(BSTEventSinkTESObjectLoadedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESObjectLoadedEventPtrArray::FUN_140452250(BSTEventSinkTESObjectLoadedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESObjectLoadedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESObjectLoadedEvent**>(data)[index]) BSTEventSinkTESObjectLoadedEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452250

// @f4 0x1404522b0
namespace f4m_1404522b0 {
struct BSTEventSinkTESObjectREFRTranslationEvent;  // BSTEventSink<TESObjectREFRTranslationEvent>

// BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectREFRTranslationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404522b0(BSTEventSinkTESObjectREFRTranslationEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESObjectREFRTranslationEventPtrArray::FUN_1404522b0(BSTEventSinkTESObjectREFRTranslationEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESObjectREFRTranslationEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESObjectREFRTranslationEvent**>(data)[index]) BSTEventSinkTESObjectREFRTranslationEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404522b0

// @f4 0x140452310
namespace f4m_140452310 {
struct BSTEventSinkTESOnPCDialogueTargetEvent;  // BSTEventSink<TESOnPCDialogueTargetEvent>

// BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOnPCDialogueTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452310(BSTEventSinkTESOnPCDialogueTargetEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESOnPCDialogueTargetEventPtrArray::FUN_140452310(BSTEventSinkTESOnPCDialogueTargetEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESOnPCDialogueTargetEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESOnPCDialogueTargetEvent**>(data)[index]) BSTEventSinkTESOnPCDialogueTargetEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452310

// @f4 0x140452370
namespace f4m_140452370 {
struct BSTEventSinkTESOpenCloseEvent;  // BSTEventSink<TESOpenCloseEvent>

// BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452370(BSTEventSinkTESOpenCloseEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESOpenCloseEventPtrArray::FUN_140452370(BSTEventSinkTESOpenCloseEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESOpenCloseEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESOpenCloseEvent**>(data)[index]) BSTEventSinkTESOpenCloseEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452370

// @f4 0x1404523d0
namespace f4m_1404523d0 {
struct BSTEventSinkTESPackageEvent;  // BSTEventSink<TESPackageEvent>

// BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPackageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404523d0(BSTEventSinkTESPackageEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESPackageEventPtrArray::FUN_1404523d0(BSTEventSinkTESPackageEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESPackageEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESPackageEvent**>(data)[index]) BSTEventSinkTESPackageEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404523d0

// @f4 0x140452430
namespace f4m_140452430 {
struct BSTEventSinkTESPerkEntryRunEvent;  // BSTEventSink<TESPerkEntryRunEvent>

// BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPerkEntryRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452430(BSTEventSinkTESPerkEntryRunEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESPerkEntryRunEventPtrArray::FUN_140452430(BSTEventSinkTESPerkEntryRunEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESPerkEntryRunEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESPerkEntryRunEvent**>(data)[index]) BSTEventSinkTESPerkEntryRunEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452430

// @f4 0x140452490
namespace f4m_140452490 {
struct BSTEventSinkTESPickNewIdleEvent;  // BSTEventSink<TESPickNewIdleEvent>

// BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickNewIdleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452490(BSTEventSinkTESPickNewIdleEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESPickNewIdleEventPtrArray::FUN_140452490(BSTEventSinkTESPickNewIdleEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESPickNewIdleEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESPickNewIdleEvent**>(data)[index]) BSTEventSinkTESPickNewIdleEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452490

// @f4 0x1404524f0
namespace f4m_1404524f0 {
struct BSTEventSinkTESPickpocketFailedEvent;  // BSTEventSink<TESPickpocketFailedEvent>

// BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickpocketFailedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404524f0(BSTEventSinkTESPickpocketFailedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESPickpocketFailedEventPtrArray::FUN_1404524f0(BSTEventSinkTESPickpocketFailedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESPickpocketFailedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESPickpocketFailedEvent**>(data)[index]) BSTEventSinkTESPickpocketFailedEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404524f0

// @f4 0x140452550
namespace f4m_140452550 {
struct BSTEventSinkTESQuestInitEvent;  // BSTEventSink<TESQuestInitEvent>

// BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestInitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452550(BSTEventSinkTESQuestInitEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESQuestInitEventPtrArray::FUN_140452550(BSTEventSinkTESQuestInitEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESQuestInitEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESQuestInitEvent**>(data)[index]) BSTEventSinkTESQuestInitEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452550

// @f4 0x1404525b0
namespace f4m_1404525b0 {
struct BSTEventSinkTESQuestStageEvent;  // BSTEventSink<TESQuestStageEvent>

// BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404525b0(BSTEventSinkTESQuestStageEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESQuestStageEventPtrArray::FUN_1404525b0(BSTEventSinkTESQuestStageEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESQuestStageEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESQuestStageEvent**>(data)[index]) BSTEventSinkTESQuestStageEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404525b0

// @f4 0x140452610
namespace f4m_140452610 {
struct BSTEventSinkTESQuestStageItemDoneEvent;  // BSTEventSink<TESQuestStageItemDoneEvent>

// BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageItemDoneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452610(BSTEventSinkTESQuestStageItemDoneEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESQuestStageItemDoneEventPtrArray::FUN_140452610(BSTEventSinkTESQuestStageItemDoneEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESQuestStageItemDoneEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESQuestStageItemDoneEvent**>(data)[index]) BSTEventSinkTESQuestStageItemDoneEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452610

// @f4 0x140452670
namespace f4m_140452670 {
struct BSTEventSinkTESQuestStartStopEvent;  // BSTEventSink<TESQuestStartStopEvent>

// BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStartStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452670(BSTEventSinkTESQuestStartStopEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESQuestStartStopEventPtrArray::FUN_140452670(BSTEventSinkTESQuestStartStopEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESQuestStartStopEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESQuestStartStopEvent**>(data)[index]) BSTEventSinkTESQuestStartStopEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452670

// @f4 0x1404526d0
namespace f4m_1404526d0 {
struct BSTEventSinkTESResetEvent;  // BSTEventSink<TESResetEvent>

// BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404526d0(BSTEventSinkTESResetEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESResetEventPtrArray::FUN_1404526d0(BSTEventSinkTESResetEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESResetEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESResetEvent**>(data)[index]) BSTEventSinkTESResetEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404526d0

// @f4 0x140452730
namespace f4m_140452730 {
struct BSTEventSinkTESResolveNPCTemplatesEvent;  // BSTEventSink<TESResolveNPCTemplatesEvent>

// BSTArray<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResolveNPCTemplatesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452730(BSTEventSinkTESResolveNPCTemplatesEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESResolveNPCTemplatesEventPtrArray::FUN_140452730(BSTEventSinkTESResolveNPCTemplatesEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESResolveNPCTemplatesEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESResolveNPCTemplatesEvent**>(data)[index]) BSTEventSinkTESResolveNPCTemplatesEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452730

// @f4 0x140452790
namespace f4m_140452790 {
struct BSTEventSinkTESSceneActionEvent;  // BSTEventSink<TESSceneActionEvent>

// BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneActionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452790(BSTEventSinkTESSceneActionEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESSceneActionEventPtrArray::FUN_140452790(BSTEventSinkTESSceneActionEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESSceneActionEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESSceneActionEvent**>(data)[index]) BSTEventSinkTESSceneActionEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452790

// @f4 0x1404527f0
namespace f4m_1404527f0 {
struct BSTEventSinkTESSceneEvent;  // BSTEventSink<TESSceneEvent>

// BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404527f0(BSTEventSinkTESSceneEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESSceneEventPtrArray::FUN_1404527f0(BSTEventSinkTESSceneEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESSceneEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESSceneEvent**>(data)[index]) BSTEventSinkTESSceneEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404527f0

// @f4 0x140452850
namespace f4m_140452850 {
struct BSTEventSinkTESScenePhaseEvent;  // BSTEventSink<TESScenePhaseEvent>

// BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESScenePhaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452850(BSTEventSinkTESScenePhaseEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESScenePhaseEventPtrArray::FUN_140452850(BSTEventSinkTESScenePhaseEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESScenePhaseEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESScenePhaseEvent**>(data)[index]) BSTEventSinkTESScenePhaseEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452850

// @f4 0x1404528b0
namespace f4m_1404528b0 {
struct BSTEventSinkTESSellEvent;  // BSTEventSink<TESSellEvent>

// BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404528b0(BSTEventSinkTESSellEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESSellEventPtrArray::FUN_1404528b0(BSTEventSinkTESSellEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESSellEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESSellEvent**>(data)[index]) BSTEventSinkTESSellEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404528b0

// @f4 0x140452910
namespace f4m_140452910 {
struct BSTEventSinkTESSleepStartEvent;  // BSTEventSink<TESSleepStartEvent>

// BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452910(BSTEventSinkTESSleepStartEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESSleepStartEventPtrArray::FUN_140452910(BSTEventSinkTESSleepStartEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESSleepStartEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESSleepStartEvent**>(data)[index]) BSTEventSinkTESSleepStartEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452910

// @f4 0x140452970
namespace f4m_140452970 {
struct BSTEventSinkTESSleepStopEvent;  // BSTEventSink<TESSleepStopEvent>

// BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452970(BSTEventSinkTESSleepStopEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESSleepStopEventPtrArray::FUN_140452970(BSTEventSinkTESSleepStopEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESSleepStopEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESSleepStopEvent**>(data)[index]) BSTEventSinkTESSleepStopEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452970

// @f4 0x1404529d0
namespace f4m_1404529d0 {
struct BSTEventSinkTESSpellCastEvent;  // BSTEventSink<TESSpellCastEvent>

// BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSpellCastEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404529d0(BSTEventSinkTESSpellCastEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESSpellCastEventPtrArray::FUN_1404529d0(BSTEventSinkTESSpellCastEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESSpellCastEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESSpellCastEvent**>(data)[index]) BSTEventSinkTESSpellCastEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404529d0

// @f4 0x140452a30
namespace f4m_140452a30 {
struct BSTEventSinkTESSwitchRaceCompleteEvent;  // BSTEventSink<TESSwitchRaceCompleteEvent>

// BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSwitchRaceCompleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452a30(BSTEventSinkTESSwitchRaceCompleteEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESSwitchRaceCompleteEventPtrArray::FUN_140452a30(BSTEventSinkTESSwitchRaceCompleteEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESSwitchRaceCompleteEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESSwitchRaceCompleteEvent**>(data)[index]) BSTEventSinkTESSwitchRaceCompleteEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452a30

// @f4 0x140452a90
namespace f4m_140452a90 {
struct BSTEventSinkTESTopicInfoEvent;  // BSTEventSink<TESTopicInfoEvent>

// BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTopicInfoEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452a90(BSTEventSinkTESTopicInfoEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESTopicInfoEventPtrArray::FUN_140452a90(BSTEventSinkTESTopicInfoEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESTopicInfoEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESTopicInfoEvent**>(data)[index]) BSTEventSinkTESTopicInfoEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452a90

// @f4 0x140452af0
namespace f4m_140452af0 {
struct BSTEventSinkTESTrackedStatsEvent;  // BSTEventSink<TESTrackedStatsEvent>

// BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrackedStatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452af0(BSTEventSinkTESTrackedStatsEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESTrackedStatsEventPtrArray::FUN_140452af0(BSTEventSinkTESTrackedStatsEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESTrackedStatsEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESTrackedStatsEvent**>(data)[index]) BSTEventSinkTESTrackedStatsEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452af0

// @f4 0x140452b50
namespace f4m_140452b50 {
struct BSTEventSinkTESTrapHitEvent;  // BSTEventSink<TESTrapHitEvent>

// BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrapHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452b50(BSTEventSinkTESTrapHitEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESTrapHitEventPtrArray::FUN_140452b50(BSTEventSinkTESTrapHitEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESTrapHitEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESTrapHitEvent**>(data)[index]) BSTEventSinkTESTrapHitEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452b50

// @f4 0x140452bb0
namespace f4m_140452bb0 {
struct BSTEventSinkTESTriggerEnterEvent;  // BSTEventSink<TESTriggerEnterEvent>

// BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452bb0(BSTEventSinkTESTriggerEnterEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESTriggerEnterEventPtrArray::FUN_140452bb0(BSTEventSinkTESTriggerEnterEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESTriggerEnterEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESTriggerEnterEvent**>(data)[index]) BSTEventSinkTESTriggerEnterEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452bb0

// @f4 0x140452c10
namespace f4m_140452c10 {
struct BSTEventSinkTESTriggerEvent;  // BSTEventSink<TESTriggerEvent>

// BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452c10(BSTEventSinkTESTriggerEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESTriggerEventPtrArray::FUN_140452c10(BSTEventSinkTESTriggerEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESTriggerEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESTriggerEvent**>(data)[index]) BSTEventSinkTESTriggerEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452c10

// @f4 0x140452c70
namespace f4m_140452c70 {
struct BSTEventSinkTESTriggerLeaveEvent;  // BSTEventSink<TESTriggerLeaveEvent>

// BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerLeaveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452c70(BSTEventSinkTESTriggerLeaveEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESTriggerLeaveEventPtrArray::FUN_140452c70(BSTEventSinkTESTriggerLeaveEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESTriggerLeaveEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESTriggerLeaveEvent**>(data)[index]) BSTEventSinkTESTriggerLeaveEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452c70

// @f4 0x140452cd0
namespace f4m_140452cd0 {
struct BSTEventSinkTESUniqueIDChangeEvent;  // BSTEventSink<TESUniqueIDChangeEvent>

// BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESUniqueIDChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452cd0(BSTEventSinkTESUniqueIDChangeEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESUniqueIDChangeEventPtrArray::FUN_140452cd0(BSTEventSinkTESUniqueIDChangeEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESUniqueIDChangeEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESUniqueIDChangeEvent**>(data)[index]) BSTEventSinkTESUniqueIDChangeEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452cd0

// @f4 0x140452d30
namespace f4m_140452d30 {
struct BSTEventSinkTESWaitStartEvent;  // BSTEventSink<TESWaitStartEvent>

// BSTArray<BSTEventSink<TESWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452d30(BSTEventSinkTESWaitStartEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESWaitStartEventPtrArray::FUN_140452d30(BSTEventSinkTESWaitStartEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESWaitStartEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESWaitStartEvent**>(data)[index]) BSTEventSinkTESWaitStartEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452d30

// @f4 0x140452d90
namespace f4m_140452d90 {
struct BSTEventSinkTESWaitStopEvent;  // BSTEventSink<TESWaitStopEvent>

// BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452d90(BSTEventSinkTESWaitStopEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESWaitStopEventPtrArray::FUN_140452d90(BSTEventSinkTESWaitStopEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESWaitStopEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESWaitStopEvent**>(data)[index]) BSTEventSinkTESWaitStopEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452d90

// @f4 0x140452df0
namespace f4m_140452df0 {
struct BSTEventSinkTerminalMenuItemRunEvent;  // BSTEventSink<TerminalMenuItemRunEvent>

// BSTArray<BSTEventSink<TerminalMenuItemRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalMenuItemRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452df0(BSTEventSinkTerminalMenuItemRunEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTerminalMenuItemRunEventPtrArray::FUN_140452df0(BSTEventSinkTerminalMenuItemRunEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTerminalMenuItemRunEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTerminalMenuItemRunEvent**>(data)[index]) BSTEventSinkTerminalMenuItemRunEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452df0

// @f4 0x140452e50
namespace f4m_140452e50 {
struct BSTEventSinkWorkshopNPCTransferEvent;  // BSTEventSink<WorkshopNPCTransferEvent>

// BSTArray<BSTEventSink<WorkshopNPCTransferEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshopNPCTransferEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452e50(BSTEventSinkWorkshopNPCTransferEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshopNPCTransferEventPtrArray::FUN_140452e50(BSTEventSinkWorkshopNPCTransferEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshopNPCTransferEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshopNPCTransferEvent**>(data)[index]) BSTEventSinkWorkshopNPCTransferEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452e50

// @f4 0x140452eb0
namespace f4m_140452eb0 {
struct BSTEventSinkTESHitEvent;  // BSTEventSink<TESHitEvent>

// BSTArray<BSTEventSink<TESHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140452eb0(BSTEventSinkTESHitEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESHitEventPtrArray::FUN_140452eb0(BSTEventSinkTESHitEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESHitEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESHitEvent**>(data)[index]) BSTEventSinkTESHitEvent*(item);
    }
    return index;
}
}   // namespace f4m_140452eb0

// @f4 0x140452f10
namespace f4m_140452f10 {
struct BSTEventSinkBGSEventProcessedEvent;  // BSTEventSink<BGSEventProcessedEvent>

// BSTArray<BSTEventSink<BGSEventProcessedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSEventProcessedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSEventProcessedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSEventProcessedEvent*));
}
}   // namespace f4m_140452f10

// @f4 0x140452f50
namespace f4m_140452f50 {
struct BSTEventSinkBGSLocationLoadedEvent;  // BSTEventSink<BGSLocationLoadedEvent>

// BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSLocationLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSLocationLoadedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSLocationLoadedEvent*));
}
}   // namespace f4m_140452f50

// @f4 0x140452f90
namespace f4m_140452f90 {
struct BSTEventSinkBGSOnPlayerCompanionDismiss;  // BSTEventSink<BGSOnPlayerCompanionDismiss>

// BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCompanionDismissPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSOnPlayerCompanionDismissPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSOnPlayerCompanionDismiss*));
}
}   // namespace f4m_140452f90

// @f4 0x140452fd0
namespace f4m_140452fd0 {
struct BSTEventSinkBGSOnPlayerCreateRobotEvent;  // BSTEventSink<BGSOnPlayerCreateRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSOnPlayerCreateRobotEvent*));
}
}   // namespace f4m_140452fd0

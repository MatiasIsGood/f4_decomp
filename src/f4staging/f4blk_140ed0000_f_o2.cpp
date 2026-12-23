// src/f4staging/f4blk_140ed0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140edf030
namespace f4m_140edf030 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1409de300(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140edf030(void* apArg1, int apArg2)
{
    FUN_1409de300(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140edf030

// @f4 0x140edf130
namespace f4m_140edf130 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140edf130(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140edf130

// @f4 0x140edf190
namespace f4m_140edf190 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140edf190(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140edf190

// @f4 0x140edf1f0
namespace f4m_140edf1f0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140edf1f0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140edf1f0

// @f4 0x140edf250
namespace f4m_140edf250 {
struct BSTEventSinkCorpseEaten_Event;  // BSTEventSink<CorpseEaten::Event>

// BSTArray<BSTEventSink<CorpseEaten::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCorpseEaten_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkCorpseEaten_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkCorpseEaten_EventPtrArray::Add(BSTEventSinkCorpseEaten_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkCorpseEaten_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkCorpseEaten_Event**>(data)[index]) BSTEventSinkCorpseEaten_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edf250

// @f4 0x140edf2b0
namespace f4m_140edf2b0 {
struct BSTEventSinkCriticalHitEvent_Event;  // BSTEventSink<CriticalHitEvent::Event>

// BSTArray<BSTEventSink<CriticalHitEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCriticalHitEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkCriticalHitEvent_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkCriticalHitEvent_EventPtrArray::Add(BSTEventSinkCriticalHitEvent_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkCriticalHitEvent_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkCriticalHitEvent_Event**>(data)[index]) BSTEventSinkCriticalHitEvent_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edf2b0

// @f4 0x140edf310
namespace f4m_140edf310 {
struct BSTEventSinkCustomMarkerUpdate_Event;  // BSTEventSink<CustomMarkerUpdate::Event>

// BSTArray<BSTEventSink<CustomMarkerUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCustomMarkerUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkCustomMarkerUpdate_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkCustomMarkerUpdate_EventPtrArray::Add(BSTEventSinkCustomMarkerUpdate_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkCustomMarkerUpdate_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkCustomMarkerUpdate_Event**>(data)[index]) BSTEventSinkCustomMarkerUpdate_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edf310

// @f4 0x140edf370
namespace f4m_140edf370 {
struct BSTEventSinkDaysJailed_Event;  // BSTEventSink<DaysJailed::Event>

// BSTArray<BSTEventSink<DaysJailed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysJailed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkDaysJailed_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkDaysJailed_EventPtrArray::Add(BSTEventSinkDaysJailed_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkDaysJailed_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkDaysJailed_Event**>(data)[index]) BSTEventSinkDaysJailed_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edf370

// @f4 0x140edf3d0
namespace f4m_140edf3d0 {
struct BSTEventSinkFatmanDeaths_Event;  // BSTEventSink<FatmanDeaths::Event>

// BSTArray<BSTEventSink<FatmanDeaths::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFatmanDeaths_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkFatmanDeaths_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkFatmanDeaths_EventPtrArray::Add(BSTEventSinkFatmanDeaths_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkFatmanDeaths_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkFatmanDeaths_Event**>(data)[index]) BSTEventSinkFatmanDeaths_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edf3d0

// @f4 0x140edf430
namespace f4m_140edf430 {
struct BSTEventSinkFinePaid_Event;  // BSTEventSink<FinePaid::Event>

// BSTArray<BSTEventSink<FinePaid::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFinePaid_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkFinePaid_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkFinePaid_EventPtrArray::Add(BSTEventSinkFinePaid_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkFinePaid_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkFinePaid_Event**>(data)[index]) BSTEventSinkFinePaid_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edf430

// @f4 0x140edf490
namespace f4m_140edf490 {
struct BSTEventSinkFirstThirdPersonSwitch_Event;  // BSTEventSink<FirstThirdPersonSwitch::Event>

// BSTArray<BSTEventSink<FirstThirdPersonSwitch::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFirstThirdPersonSwitch_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkFirstThirdPersonSwitch_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkFirstThirdPersonSwitch_EventPtrArray::Add(BSTEventSinkFirstThirdPersonSwitch_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkFirstThirdPersonSwitch_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkFirstThirdPersonSwitch_Event**>(data)[index]) BSTEventSinkFirstThirdPersonSwitch_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edf490

// @f4 0x140edf4f0
namespace f4m_140edf4f0 {
struct BSTEventSinkFusionCoreConsumed_Event;  // BSTEventSink<FusionCoreConsumed::Event>

// BSTArray<BSTEventSink<FusionCoreConsumed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreConsumed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkFusionCoreConsumed_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkFusionCoreConsumed_EventPtrArray::Add(BSTEventSinkFusionCoreConsumed_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkFusionCoreConsumed_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkFusionCoreConsumed_Event**>(data)[index]) BSTEventSinkFusionCoreConsumed_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edf4f0

// @f4 0x140edf550
namespace f4m_140edf550 {
struct BSTEventSinkFusionCoreEjected_Event;  // BSTEventSink<FusionCoreEjected::Event>

// BSTArray<BSTEventSink<FusionCoreEjected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreEjected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkFusionCoreEjected_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkFusionCoreEjected_EventPtrArray::Add(BSTEventSinkFusionCoreEjected_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkFusionCoreEjected_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkFusionCoreEjected_Event**>(data)[index]) BSTEventSinkFusionCoreEjected_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edf550

// @f4 0x140edf5b0
namespace f4m_140edf5b0 {
struct BSTEventSinkHolotapeStateChanged_Event;  // BSTEventSink<HolotapeStateChanged::Event>

// BSTArray<BSTEventSink<HolotapeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkHolotapeStateChanged_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkHolotapeStateChanged_EventPtrArray::Add(BSTEventSinkHolotapeStateChanged_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkHolotapeStateChanged_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkHolotapeStateChanged_Event**>(data)[index]) BSTEventSinkHolotapeStateChanged_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edf5b0

// @f4 0x140edf610
namespace f4m_140edf610 {
struct BSTEventSinkInvestmentMade_Event;  // BSTEventSink<InvestmentMade::Event>

// BSTArray<BSTEventSink<InvestmentMade::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvestmentMade_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkInvestmentMade_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkInvestmentMade_EventPtrArray::Add(BSTEventSinkInvestmentMade_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkInvestmentMade_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkInvestmentMade_Event**>(data)[index]) BSTEventSinkInvestmentMade_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edf610

// @f4 0x140edf670
namespace f4m_140edf670 {
struct BSTEventSinkItemCrafted_Event;  // BSTEventSink<ItemCrafted::Event>

// BSTArray<BSTEventSink<ItemCrafted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemCrafted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkItemCrafted_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkItemCrafted_EventPtrArray::Add(BSTEventSinkItemCrafted_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkItemCrafted_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkItemCrafted_Event**>(data)[index]) BSTEventSinkItemCrafted_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edf670

// @f4 0x140edf6d0
namespace f4m_140edf6d0 {
struct BSTEventSinkItemPickpocketed_Event;  // BSTEventSink<ItemPickpocketed::Event>

// BSTArray<BSTEventSink<ItemPickpocketed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemPickpocketed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkItemPickpocketed_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkItemPickpocketed_EventPtrArray::Add(BSTEventSinkItemPickpocketed_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkItemPickpocketed_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkItemPickpocketed_Event**>(data)[index]) BSTEventSinkItemPickpocketed_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edf6d0

// @f4 0x140edf730
namespace f4m_140edf730 {
struct BSTEventSinkItemSteal_Event;  // BSTEventSink<ItemSteal::Event>

// BSTArray<BSTEventSink<ItemSteal::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemSteal_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkItemSteal_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkItemSteal_EventPtrArray::Add(BSTEventSinkItemSteal_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkItemSteal_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkItemSteal_Event**>(data)[index]) BSTEventSinkItemSteal_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edf730

// @f4 0x140edf790
namespace f4m_140edf790 {
struct BSTEventSinkJailEscape_Event;  // BSTEventSink<JailEscape::Event>

// BSTArray<BSTEventSink<JailEscape::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailEscape_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkJailEscape_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkJailEscape_EventPtrArray::Add(BSTEventSinkJailEscape_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkJailEscape_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkJailEscape_Event**>(data)[index]) BSTEventSinkJailEscape_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edf790

// @f4 0x140edf7f0
namespace f4m_140edf7f0 {
struct BSTEventSinkJailing_Event;  // BSTEventSink<Jailing::Event>

// BSTArray<BSTEventSink<Jailing::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailing_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkJailing_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkJailing_EventPtrArray::Add(BSTEventSinkJailing_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkJailing_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkJailing_Event**>(data)[index]) BSTEventSinkJailing_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edf7f0

// @f4 0x140edf850
namespace f4m_140edf850 {
struct BSTEventSinkJunkItemFound_Event;  // BSTEventSink<JunkItemFound::Event>

// BSTArray<BSTEventSink<JunkItemFound::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJunkItemFound_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkJunkItemFound_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkJunkItemFound_EventPtrArray::Add(BSTEventSinkJunkItemFound_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkJunkItemFound_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkJunkItemFound_Event**>(data)[index]) BSTEventSinkJunkItemFound_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edf850

// @f4 0x140edf8b0
namespace f4m_140edf8b0 {
struct BSTEventSinkLevelIncrease_Event;  // BSTEventSink<LevelIncrease::Event>

// BSTArray<BSTEventSink<LevelIncrease::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLevelIncrease_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkLevelIncrease_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkLevelIncrease_EventPtrArray::Add(BSTEventSinkLevelIncrease_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkLevelIncrease_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkLevelIncrease_Event**>(data)[index]) BSTEventSinkLevelIncrease_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edf8b0

// @f4 0x140edf910
namespace f4m_140edf910 {
struct BSTEventSinkLocationMarkerArrayUpdate_Event;  // BSTEventSink<LocationMarkerArrayUpdate::Event>

// BSTArray<BSTEventSink<LocationMarkerArrayUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkLocationMarkerArrayUpdate_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray::Add(BSTEventSinkLocationMarkerArrayUpdate_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkLocationMarkerArrayUpdate_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkLocationMarkerArrayUpdate_Event**>(data)[index]) BSTEventSinkLocationMarkerArrayUpdate_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edf910

// @f4 0x140edf970
namespace f4m_140edf970 {
struct BSTEventSinkMineDisarmed_Event;  // BSTEventSink<MineDisarmed::Event>

// BSTArray<BSTEventSink<MineDisarmed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMineDisarmed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkMineDisarmed_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkMineDisarmed_EventPtrArray::Add(BSTEventSinkMineDisarmed_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkMineDisarmed_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkMineDisarmed_Event**>(data)[index]) BSTEventSinkMineDisarmed_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edf970

// @f4 0x140edf9d0
namespace f4m_140edf9d0 {
struct BSTEventSinkMysteriousStrangerVisits_Event;  // BSTEventSink<MysteriousStrangerVisits::Event>

// BSTArray<BSTEventSink<MysteriousStrangerVisits::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMysteriousStrangerVisits_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkMysteriousStrangerVisits_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkMysteriousStrangerVisits_EventPtrArray::Add(BSTEventSinkMysteriousStrangerVisits_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkMysteriousStrangerVisits_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkMysteriousStrangerVisits_Event**>(data)[index]) BSTEventSinkMysteriousStrangerVisits_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edf9d0

// @f4 0x140edfa30
namespace f4m_140edfa30 {
struct BSTEventSinkPlayerActiveEffectChanged_Event;  // BSTEventSink<PlayerActiveEffectChanged::Event>

// BSTArray<BSTEventSink<PlayerActiveEffectChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActiveEffectChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPlayerActiveEffectChanged_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPlayerActiveEffectChanged_EventPtrArray::Add(BSTEventSinkPlayerActiveEffectChanged_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPlayerActiveEffectChanged_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPlayerActiveEffectChanged_Event**>(data)[index]) BSTEventSinkPlayerActiveEffectChanged_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edfa30

// @f4 0x140edfa90
namespace f4m_140edfa90 {
struct BSTEventSinkPlayerAddicted_Event;  // BSTEventSink<PlayerAddicted::Event>

// BSTArray<BSTEventSink<PlayerAddicted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAddicted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPlayerAddicted_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPlayerAddicted_EventPtrArray::Add(BSTEventSinkPlayerAddicted_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPlayerAddicted_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPlayerAddicted_Event**>(data)[index]) BSTEventSinkPlayerAddicted_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edfa90

// @f4 0x140edfaf0
namespace f4m_140edfaf0 {
struct BSTEventSinkPlayerCharacterQuestEvent_Event;  // BSTEventSink<PlayerCharacterQuestEvent::Event>

// BSTArray<BSTEventSink<PlayerCharacterQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPlayerCharacterQuestEvent_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray::Add(BSTEventSinkPlayerCharacterQuestEvent_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPlayerCharacterQuestEvent_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPlayerCharacterQuestEvent_Event**>(data)[index]) BSTEventSinkPlayerCharacterQuestEvent_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edfaf0

// @f4 0x140edfb50
namespace f4m_140edfb50 {
struct BSTEventSinkPlayerDifficultySettingChanged_Event;  // BSTEventSink<PlayerDifficultySettingChanged::Event>

// BSTArray<BSTEventSink<PlayerDifficultySettingChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPlayerDifficultySettingChanged_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray::Add(BSTEventSinkPlayerDifficultySettingChanged_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPlayerDifficultySettingChanged_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPlayerDifficultySettingChanged_Event**>(data)[index]) BSTEventSinkPlayerDifficultySettingChanged_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edfb50

// @f4 0x140edfbb0
namespace f4m_140edfbb0 {
struct BSTEventSinkPlayerInDialogueChanged_Event;  // BSTEventSink<PlayerInDialogueChanged::Event>

// BSTArray<BSTEventSink<PlayerInDialogueChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerInDialogueChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPlayerInDialogueChanged_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPlayerInDialogueChanged_EventPtrArray::Add(BSTEventSinkPlayerInDialogueChanged_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPlayerInDialogueChanged_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPlayerInDialogueChanged_Event**>(data)[index]) BSTEventSinkPlayerInDialogueChanged_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edfbb0

// @f4 0x140edfc10
namespace f4m_140edfc10 {
struct BSTEventSinkPlayerLifeStateChanged_Event;  // BSTEventSink<PlayerLifeStateChanged::Event>

// BSTArray<BSTEventSink<PlayerLifeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerLifeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPlayerLifeStateChanged_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPlayerLifeStateChanged_EventPtrArray::Add(BSTEventSinkPlayerLifeStateChanged_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPlayerLifeStateChanged_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPlayerLifeStateChanged_Event**>(data)[index]) BSTEventSinkPlayerLifeStateChanged_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edfc10

// @f4 0x140edfc70
namespace f4m_140edfc70 {
struct BSTEventSinkPoisonedWeapon_Event;  // BSTEventSink<PoisonedWeapon::Event>

// BSTArray<BSTEventSink<PoisonedWeapon::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPoisonedWeapon_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPoisonedWeapon_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPoisonedWeapon_EventPtrArray::Add(BSTEventSinkPoisonedWeapon_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPoisonedWeapon_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPoisonedWeapon_Event**>(data)[index]) BSTEventSinkPoisonedWeapon_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edfc70

// @f4 0x140edfcd0
namespace f4m_140edfcd0 {
struct BSTEventSinkRelationshipChange_Event;  // BSTEventSink<RelationshipChange::Event>

// BSTArray<BSTEventSink<RelationshipChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRelationshipChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkRelationshipChange_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkRelationshipChange_EventPtrArray::Add(BSTEventSinkRelationshipChange_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkRelationshipChange_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkRelationshipChange_Event**>(data)[index]) BSTEventSinkRelationshipChange_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edfcd0

// @f4 0x140edfd30
namespace f4m_140edfd30 {
struct BSTEventSinkRicochetHit_Event;  // BSTEventSink<RicochetHit::Event>

// BSTArray<BSTEventSink<RicochetHit::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRicochetHit_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkRicochetHit_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkRicochetHit_EventPtrArray::Add(BSTEventSinkRicochetHit_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkRicochetHit_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkRicochetHit_Event**>(data)[index]) BSTEventSinkRicochetHit_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edfd30

// @f4 0x140edfd90
namespace f4m_140edfd90 {
struct BSTEventSinkSandmanKill_Event;  // BSTEventSink<SandmanKill::Event>

// BSTArray<BSTEventSink<SandmanKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSandmanKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkSandmanKill_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkSandmanKill_EventPtrArray::Add(BSTEventSinkSandmanKill_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkSandmanKill_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkSandmanKill_Event**>(data)[index]) BSTEventSinkSandmanKill_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edfd90

// @f4 0x140edfdf0
namespace f4m_140edfdf0 {
struct BSTEventSinkSpeechChallengeSucceeded_Event;  // BSTEventSink<SpeechChallengeSucceeded::Event>

// BSTArray<BSTEventSink<SpeechChallengeSucceeded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpeechChallengeSucceeded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkSpeechChallengeSucceeded_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkSpeechChallengeSucceeded_EventPtrArray::Add(BSTEventSinkSpeechChallengeSucceeded_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkSpeechChallengeSucceeded_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkSpeechChallengeSucceeded_Event**>(data)[index]) BSTEventSinkSpeechChallengeSucceeded_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edfdf0

// @f4 0x140edfe50
namespace f4m_140edfe50 {
struct BSTEventSinkTerminalHacked_Event;  // BSTEventSink<TerminalHacked::Event>

// BSTArray<BSTEventSink<TerminalHacked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalHacked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkTerminalHacked_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTerminalHacked_EventPtrArray::Add(BSTEventSinkTerminalHacked_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTerminalHacked_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTerminalHacked_Event**>(data)[index]) BSTEventSinkTerminalHacked_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edfe50

// @f4 0x140edfeb0
namespace f4m_140edfeb0 {
struct BSTEventSinkTravelMarkerStateChange_Event;  // BSTEventSink<TravelMarkerStateChange::Event>

// BSTArray<BSTEventSink<TravelMarkerStateChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTravelMarkerStateChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkTravelMarkerStateChange_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTravelMarkerStateChange_EventPtrArray::Add(BSTEventSinkTravelMarkerStateChange_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTravelMarkerStateChange_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTravelMarkerStateChange_Event**>(data)[index]) BSTEventSinkTravelMarkerStateChange_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edfeb0

// @f4 0x140edff10
namespace f4m_140edff10 {
struct BSTEventSinkWeaponAttack_Event;  // BSTEventSink<WeaponAttack::Event>

// BSTArray<BSTEventSink<WeaponAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkWeaponAttack_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWeaponAttack_EventPtrArray::Add(BSTEventSinkWeaponAttack_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWeaponAttack_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWeaponAttack_Event**>(data)[index]) BSTEventSinkWeaponAttack_Event*(item);
    }
    return index;
}
}   // namespace f4m_140edff10

// @f4 0x140edff70
namespace f4m_140edff70 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage_140edff70;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_140edff70> SmallPointerAllocator_140edff70;

// An array of up to 4 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_140edff70 : public SmallPointerStorage_140edff70
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140edff70(SmallPointerArray_140edff70* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_140edff70 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_140edff70

// @f4 0x140edfff0
namespace f4m_140edfff0 {
// BSTTuple<int,int>
struct BSTTupleIntInt {
    BSTTupleIntInt(const BSTTupleIntInt& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<int,int>, BSTArrayHeapAllocator>
struct BSTTupleIntIntArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTTupleIntInt&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSTTupleIntIntArray::Add(BSTTupleIntInt&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleIntInt));
    new (&static_cast<BSTTupleIntInt*>(data)[index]) BSTTupleIntInt(static_cast<BSTTupleIntInt&&>(item));
    return index;
}
}   // namespace f4m_140edfff0

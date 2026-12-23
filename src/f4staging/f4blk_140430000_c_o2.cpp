// src/f4staging/f4blk_140430000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14043c030
namespace f4m_14043c030 {
struct BSTEventSinkTESOpenCloseEvent;  // BSTEventSink<TESOpenCloseEvent>

// BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESOpenCloseEvent>*, BSTEventSink<TESOpenCloseEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESOpenCloseEventEqualFunctor {
    bool operator()(const BSTEventSinkTESOpenCloseEvent* a, const BSTEventSinkTESOpenCloseEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043c030(BSTEventSinkTESOpenCloseEventPtrArray& array, BSTEventSinkTESOpenCloseEvent*& key, uint32_t start, BSTEventSinkTESOpenCloseEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESOpenCloseEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c030

// @f4 0x14043c080
namespace f4m_14043c080 {
struct BSTEventSinkTESOpenCloseEvent;  // BSTEventSink<TESOpenCloseEvent>

// BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043c080(BSTEventSinkTESOpenCloseEventPtrArray& array, BSTEventSinkTESOpenCloseEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESOpenCloseEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c080

// @f4 0x14043c0d0
namespace f4m_14043c0d0 {
struct BSTEventSinkTESPackageEvent;  // BSTEventSink<TESPackageEvent>

// BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPackageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPackageEvent>*, BSTEventSink<TESPackageEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPackageEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPackageEvent* a, const BSTEventSinkTESPackageEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043c0d0(BSTEventSinkTESPackageEventPtrArray& array, BSTEventSinkTESPackageEvent*& key, uint32_t start, BSTEventSinkTESPackageEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESPackageEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c0d0

// @f4 0x14043c120
namespace f4m_14043c120 {
struct BSTEventSinkTESPackageEvent;  // BSTEventSink<TESPackageEvent>

// BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPackageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043c120(BSTEventSinkTESPackageEventPtrArray& array, BSTEventSinkTESPackageEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPackageEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c120

// @f4 0x14043c170
namespace f4m_14043c170 {
struct BSTEventSinkTESPerkEntryRunEvent;  // BSTEventSink<TESPerkEntryRunEvent>

// BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPerkEntryRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPerkEntryRunEvent>*, BSTEventSink<TESPerkEntryRunEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPerkEntryRunEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPerkEntryRunEvent* a, const BSTEventSinkTESPerkEntryRunEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043c170(BSTEventSinkTESPerkEntryRunEventPtrArray& array, BSTEventSinkTESPerkEntryRunEvent*& key, uint32_t start, BSTEventSinkTESPerkEntryRunEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESPerkEntryRunEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c170

// @f4 0x14043c1c0
namespace f4m_14043c1c0 {
struct BSTEventSinkTESPerkEntryRunEvent;  // BSTEventSink<TESPerkEntryRunEvent>

// BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPerkEntryRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043c1c0(BSTEventSinkTESPerkEntryRunEventPtrArray& array, BSTEventSinkTESPerkEntryRunEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPerkEntryRunEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c1c0

// @f4 0x14043c210
namespace f4m_14043c210 {
struct BSTEventSinkTESPickNewIdleEvent;  // BSTEventSink<TESPickNewIdleEvent>

// BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickNewIdleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPickNewIdleEvent>*, BSTEventSink<TESPickNewIdleEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPickNewIdleEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPickNewIdleEvent* a, const BSTEventSinkTESPickNewIdleEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043c210(BSTEventSinkTESPickNewIdleEventPtrArray& array, BSTEventSinkTESPickNewIdleEvent*& key, uint32_t start, BSTEventSinkTESPickNewIdleEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESPickNewIdleEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c210

// @f4 0x14043c260
namespace f4m_14043c260 {
struct BSTEventSinkTESPickNewIdleEvent;  // BSTEventSink<TESPickNewIdleEvent>

// BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickNewIdleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043c260(BSTEventSinkTESPickNewIdleEventPtrArray& array, BSTEventSinkTESPickNewIdleEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPickNewIdleEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c260

// @f4 0x14043c2b0
namespace f4m_14043c2b0 {
struct BSTEventSinkTESPickpocketFailedEvent;  // BSTEventSink<TESPickpocketFailedEvent>

// BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickpocketFailedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPickpocketFailedEvent>*, BSTEventSink<TESPickpocketFailedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPickpocketFailedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPickpocketFailedEvent* a, const BSTEventSinkTESPickpocketFailedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043c2b0(BSTEventSinkTESPickpocketFailedEventPtrArray& array, BSTEventSinkTESPickpocketFailedEvent*& key, uint32_t start, BSTEventSinkTESPickpocketFailedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESPickpocketFailedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c2b0

// @f4 0x14043c300
namespace f4m_14043c300 {
struct BSTEventSinkTESPickpocketFailedEvent;  // BSTEventSink<TESPickpocketFailedEvent>

// BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickpocketFailedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043c300(BSTEventSinkTESPickpocketFailedEventPtrArray& array, BSTEventSinkTESPickpocketFailedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPickpocketFailedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c300

// @f4 0x14043c350
namespace f4m_14043c350 {
struct BSTEventSinkTESQuestInitEvent;  // BSTEventSink<TESQuestInitEvent>

// BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestInitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestInitEvent>*, BSTEventSink<TESQuestInitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestInitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestInitEvent* a, const BSTEventSinkTESQuestInitEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043c350(BSTEventSinkTESQuestInitEventPtrArray& array, BSTEventSinkTESQuestInitEvent*& key, uint32_t start, BSTEventSinkTESQuestInitEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESQuestInitEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c350

// @f4 0x14043c3a0
namespace f4m_14043c3a0 {
struct BSTEventSinkTESQuestInitEvent;  // BSTEventSink<TESQuestInitEvent>

// BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestInitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043c3a0(BSTEventSinkTESQuestInitEventPtrArray& array, BSTEventSinkTESQuestInitEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestInitEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c3a0

// @f4 0x14043c3f0
namespace f4m_14043c3f0 {
struct BSTEventSinkTESQuestStageEvent;  // BSTEventSink<TESQuestStageEvent>

// BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestStageEvent>*, BSTEventSink<TESQuestStageEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestStageEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestStageEvent* a, const BSTEventSinkTESQuestStageEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043c3f0(BSTEventSinkTESQuestStageEventPtrArray& array, BSTEventSinkTESQuestStageEvent*& key, uint32_t start, BSTEventSinkTESQuestStageEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESQuestStageEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c3f0

// @f4 0x14043c440
namespace f4m_14043c440 {
struct BSTEventSinkTESQuestStageEvent;  // BSTEventSink<TESQuestStageEvent>

// BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043c440(BSTEventSinkTESQuestStageEventPtrArray& array, BSTEventSinkTESQuestStageEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestStageEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c440

// @f4 0x14043c490
namespace f4m_14043c490 {
struct BSTEventSinkTESQuestStageItemDoneEvent;  // BSTEventSink<TESQuestStageItemDoneEvent>

// BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageItemDoneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTEventSink<TESQuestStageItemDoneEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestStageItemDoneEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestStageItemDoneEvent* a, const BSTEventSinkTESQuestStageItemDoneEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043c490(BSTEventSinkTESQuestStageItemDoneEventPtrArray& array, BSTEventSinkTESQuestStageItemDoneEvent*& key, uint32_t start, BSTEventSinkTESQuestStageItemDoneEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESQuestStageItemDoneEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c490

// @f4 0x14043c4e0
namespace f4m_14043c4e0 {
struct BSTEventSinkTESQuestStageItemDoneEvent;  // BSTEventSink<TESQuestStageItemDoneEvent>

// BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageItemDoneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043c4e0(BSTEventSinkTESQuestStageItemDoneEventPtrArray& array, BSTEventSinkTESQuestStageItemDoneEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestStageItemDoneEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c4e0

// @f4 0x14043c530
namespace f4m_14043c530 {
struct BSTEventSinkTESQuestStartStopEvent;  // BSTEventSink<TESQuestStartStopEvent>

// BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStartStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestStartStopEvent>*, BSTEventSink<TESQuestStartStopEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestStartStopEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestStartStopEvent* a, const BSTEventSinkTESQuestStartStopEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043c530(BSTEventSinkTESQuestStartStopEventPtrArray& array, BSTEventSinkTESQuestStartStopEvent*& key, uint32_t start, BSTEventSinkTESQuestStartStopEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESQuestStartStopEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c530

// @f4 0x14043c580
namespace f4m_14043c580 {
struct BSTEventSinkTESQuestStartStopEvent;  // BSTEventSink<TESQuestStartStopEvent>

// BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStartStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043c580(BSTEventSinkTESQuestStartStopEventPtrArray& array, BSTEventSinkTESQuestStartStopEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestStartStopEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c580

// @f4 0x14043c5d0
namespace f4m_14043c5d0 {
struct BSTEventSinkTESResetEvent;  // BSTEventSink<TESResetEvent>

// BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESResetEvent>*, BSTEventSink<TESResetEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESResetEventEqualFunctor {
    bool operator()(const BSTEventSinkTESResetEvent* a, const BSTEventSinkTESResetEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043c5d0(BSTEventSinkTESResetEventPtrArray& array, BSTEventSinkTESResetEvent*& key, uint32_t start, BSTEventSinkTESResetEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESResetEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c5d0

// @f4 0x14043c620
namespace f4m_14043c620 {
struct BSTEventSinkTESResetEvent;  // BSTEventSink<TESResetEvent>

// BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043c620(BSTEventSinkTESResetEventPtrArray& array, BSTEventSinkTESResetEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESResetEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c620

// @f4 0x14043c670
namespace f4m_14043c670 {
struct BSTEventSinkTESResolveNPCTemplatesEvent;  // BSTEventSink<TESResolveNPCTemplatesEvent>

// BSTArray<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResolveNPCTemplatesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTEventSink<TESResolveNPCTemplatesEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESResolveNPCTemplatesEventEqualFunctor {
    bool operator()(const BSTEventSinkTESResolveNPCTemplatesEvent* a, const BSTEventSinkTESResolveNPCTemplatesEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043c670(BSTEventSinkTESResolveNPCTemplatesEventPtrArray& array, BSTEventSinkTESResolveNPCTemplatesEvent*& key, uint32_t start, BSTEventSinkTESResolveNPCTemplatesEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESResolveNPCTemplatesEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c670

// @f4 0x14043c6c0
namespace f4m_14043c6c0 {
struct BSTEventSinkTESResolveNPCTemplatesEvent;  // BSTEventSink<TESResolveNPCTemplatesEvent>

// BSTArray<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResolveNPCTemplatesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043c6c0(BSTEventSinkTESResolveNPCTemplatesEventPtrArray& array, BSTEventSinkTESResolveNPCTemplatesEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESResolveNPCTemplatesEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c6c0

// @f4 0x14043c710
namespace f4m_14043c710 {
struct BSTEventSinkTESSceneActionEvent;  // BSTEventSink<TESSceneActionEvent>

// BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneActionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSceneActionEvent>*, BSTEventSink<TESSceneActionEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSceneActionEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSceneActionEvent* a, const BSTEventSinkTESSceneActionEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043c710(BSTEventSinkTESSceneActionEventPtrArray& array, BSTEventSinkTESSceneActionEvent*& key, uint32_t start, BSTEventSinkTESSceneActionEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSceneActionEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c710

// @f4 0x14043c760
namespace f4m_14043c760 {
struct BSTEventSinkTESSceneActionEvent;  // BSTEventSink<TESSceneActionEvent>

// BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneActionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043c760(BSTEventSinkTESSceneActionEventPtrArray& array, BSTEventSinkTESSceneActionEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSceneActionEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c760

// @f4 0x14043c7b0
namespace f4m_14043c7b0 {
struct BSTEventSinkTESSceneEvent;  // BSTEventSink<TESSceneEvent>

// BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSceneEvent>*, BSTEventSink<TESSceneEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSceneEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSceneEvent* a, const BSTEventSinkTESSceneEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043c7b0(BSTEventSinkTESSceneEventPtrArray& array, BSTEventSinkTESSceneEvent*& key, uint32_t start, BSTEventSinkTESSceneEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSceneEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c7b0

// @f4 0x14043c800
namespace f4m_14043c800 {
struct BSTEventSinkTESSceneEvent;  // BSTEventSink<TESSceneEvent>

// BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043c800(BSTEventSinkTESSceneEventPtrArray& array, BSTEventSinkTESSceneEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSceneEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c800

// @f4 0x14043c850
namespace f4m_14043c850 {
struct BSTEventSinkTESScenePhaseEvent;  // BSTEventSink<TESScenePhaseEvent>

// BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESScenePhaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESScenePhaseEvent>*, BSTEventSink<TESScenePhaseEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESScenePhaseEventEqualFunctor {
    bool operator()(const BSTEventSinkTESScenePhaseEvent* a, const BSTEventSinkTESScenePhaseEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043c850(BSTEventSinkTESScenePhaseEventPtrArray& array, BSTEventSinkTESScenePhaseEvent*& key, uint32_t start, BSTEventSinkTESScenePhaseEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESScenePhaseEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c850

// @f4 0x14043c8a0
namespace f4m_14043c8a0 {
struct BSTEventSinkTESScenePhaseEvent;  // BSTEventSink<TESScenePhaseEvent>

// BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESScenePhaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043c8a0(BSTEventSinkTESScenePhaseEventPtrArray& array, BSTEventSinkTESScenePhaseEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESScenePhaseEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c8a0

// @f4 0x14043c8f0
namespace f4m_14043c8f0 {
struct BSTEventSinkTESSellEvent;  // BSTEventSink<TESSellEvent>

// BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSellEvent>*, BSTEventSink<TESSellEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSellEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSellEvent* a, const BSTEventSinkTESSellEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043c8f0(BSTEventSinkTESSellEventPtrArray& array, BSTEventSinkTESSellEvent*& key, uint32_t start, BSTEventSinkTESSellEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSellEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c8f0

// @f4 0x14043c940
namespace f4m_14043c940 {
struct BSTEventSinkTESSellEvent;  // BSTEventSink<TESSellEvent>

// BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043c940(BSTEventSinkTESSellEventPtrArray& array, BSTEventSinkTESSellEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSellEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c940

// @f4 0x14043c990
namespace f4m_14043c990 {
struct BSTEventSinkTESSleepStartEvent;  // BSTEventSink<TESSleepStartEvent>

// BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSleepStartEvent>*, BSTEventSink<TESSleepStartEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSleepStartEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSleepStartEvent* a, const BSTEventSinkTESSleepStartEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043c990(BSTEventSinkTESSleepStartEventPtrArray& array, BSTEventSinkTESSleepStartEvent*& key, uint32_t start, BSTEventSinkTESSleepStartEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSleepStartEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c990

// @f4 0x14043c9e0
namespace f4m_14043c9e0 {
struct BSTEventSinkTESSleepStartEvent;  // BSTEventSink<TESSleepStartEvent>

// BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043c9e0(BSTEventSinkTESSleepStartEventPtrArray& array, BSTEventSinkTESSleepStartEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSleepStartEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043c9e0

// @f4 0x14043ca30
namespace f4m_14043ca30 {
struct BSTEventSinkTESSleepStopEvent;  // BSTEventSink<TESSleepStopEvent>

// BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSleepStopEvent>*, BSTEventSink<TESSleepStopEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSleepStopEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSleepStopEvent* a, const BSTEventSinkTESSleepStopEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043ca30(BSTEventSinkTESSleepStopEventPtrArray& array, BSTEventSinkTESSleepStopEvent*& key, uint32_t start, BSTEventSinkTESSleepStopEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSleepStopEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043ca30

// @f4 0x14043ca80
namespace f4m_14043ca80 {
struct BSTEventSinkTESSleepStopEvent;  // BSTEventSink<TESSleepStopEvent>

// BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043ca80(BSTEventSinkTESSleepStopEventPtrArray& array, BSTEventSinkTESSleepStopEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSleepStopEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043ca80

// @f4 0x14043cad0
namespace f4m_14043cad0 {
struct BSTEventSinkTESSpellCastEvent;  // BSTEventSink<TESSpellCastEvent>

// BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSpellCastEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSpellCastEvent>*, BSTEventSink<TESSpellCastEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSpellCastEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSpellCastEvent* a, const BSTEventSinkTESSpellCastEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043cad0(BSTEventSinkTESSpellCastEventPtrArray& array, BSTEventSinkTESSpellCastEvent*& key, uint32_t start, BSTEventSinkTESSpellCastEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSpellCastEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043cad0

// @f4 0x14043cb20
namespace f4m_14043cb20 {
struct BSTEventSinkTESSpellCastEvent;  // BSTEventSink<TESSpellCastEvent>

// BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSpellCastEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043cb20(BSTEventSinkTESSpellCastEventPtrArray& array, BSTEventSinkTESSpellCastEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSpellCastEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043cb20

// @f4 0x14043cb70
namespace f4m_14043cb70 {
struct BSTEventSinkTESSwitchRaceCompleteEvent;  // BSTEventSink<TESSwitchRaceCompleteEvent>

// BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSwitchRaceCompleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTEventSink<TESSwitchRaceCompleteEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSwitchRaceCompleteEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSwitchRaceCompleteEvent* a, const BSTEventSinkTESSwitchRaceCompleteEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043cb70(BSTEventSinkTESSwitchRaceCompleteEventPtrArray& array, BSTEventSinkTESSwitchRaceCompleteEvent*& key, uint32_t start, BSTEventSinkTESSwitchRaceCompleteEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSwitchRaceCompleteEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043cb70

// @f4 0x14043cbc0
namespace f4m_14043cbc0 {
struct BSTEventSinkTESSwitchRaceCompleteEvent;  // BSTEventSink<TESSwitchRaceCompleteEvent>

// BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSwitchRaceCompleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043cbc0(BSTEventSinkTESSwitchRaceCompleteEventPtrArray& array, BSTEventSinkTESSwitchRaceCompleteEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSwitchRaceCompleteEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043cbc0

// @f4 0x14043cc10
namespace f4m_14043cc10 {
struct BSTEventSinkTESTopicInfoEvent;  // BSTEventSink<TESTopicInfoEvent>

// BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTopicInfoEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTopicInfoEvent>*, BSTEventSink<TESTopicInfoEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTopicInfoEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTopicInfoEvent* a, const BSTEventSinkTESTopicInfoEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043cc10(BSTEventSinkTESTopicInfoEventPtrArray& array, BSTEventSinkTESTopicInfoEvent*& key, uint32_t start, BSTEventSinkTESTopicInfoEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTopicInfoEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043cc10

// @f4 0x14043cc60
namespace f4m_14043cc60 {
struct BSTEventSinkTESTopicInfoEvent;  // BSTEventSink<TESTopicInfoEvent>

// BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTopicInfoEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043cc60(BSTEventSinkTESTopicInfoEventPtrArray& array, BSTEventSinkTESTopicInfoEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTopicInfoEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043cc60

// @f4 0x14043ccb0
namespace f4m_14043ccb0 {
struct BSTEventSinkTESTrackedStatsEvent;  // BSTEventSink<TESTrackedStatsEvent>

// BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrackedStatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTrackedStatsEvent>*, BSTEventSink<TESTrackedStatsEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTrackedStatsEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTrackedStatsEvent* a, const BSTEventSinkTESTrackedStatsEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043ccb0(BSTEventSinkTESTrackedStatsEventPtrArray& array, BSTEventSinkTESTrackedStatsEvent*& key, uint32_t start, BSTEventSinkTESTrackedStatsEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTrackedStatsEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043ccb0

// @f4 0x14043cd00
namespace f4m_14043cd00 {
struct BSTEventSinkTESTrackedStatsEvent;  // BSTEventSink<TESTrackedStatsEvent>

// BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrackedStatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043cd00(BSTEventSinkTESTrackedStatsEventPtrArray& array, BSTEventSinkTESTrackedStatsEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTrackedStatsEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043cd00

// @f4 0x14043cd50
namespace f4m_14043cd50 {
struct BSTEventSinkTESTrapHitEvent;  // BSTEventSink<TESTrapHitEvent>

// BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrapHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTrapHitEvent>*, BSTEventSink<TESTrapHitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTrapHitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTrapHitEvent* a, const BSTEventSinkTESTrapHitEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043cd50(BSTEventSinkTESTrapHitEventPtrArray& array, BSTEventSinkTESTrapHitEvent*& key, uint32_t start, BSTEventSinkTESTrapHitEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTrapHitEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043cd50

// @f4 0x14043cda0
namespace f4m_14043cda0 {
struct BSTEventSinkTESTrapHitEvent;  // BSTEventSink<TESTrapHitEvent>

// BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrapHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043cda0(BSTEventSinkTESTrapHitEventPtrArray& array, BSTEventSinkTESTrapHitEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTrapHitEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043cda0

// @f4 0x14043cdf0
namespace f4m_14043cdf0 {
struct BSTEventSinkTESTriggerEnterEvent;  // BSTEventSink<TESTriggerEnterEvent>

// BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTriggerEnterEvent>*, BSTEventSink<TESTriggerEnterEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTriggerEnterEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTriggerEnterEvent* a, const BSTEventSinkTESTriggerEnterEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043cdf0(BSTEventSinkTESTriggerEnterEventPtrArray& array, BSTEventSinkTESTriggerEnterEvent*& key, uint32_t start, BSTEventSinkTESTriggerEnterEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTriggerEnterEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043cdf0

// @f4 0x14043ce40
namespace f4m_14043ce40 {
struct BSTEventSinkTESTriggerEnterEvent;  // BSTEventSink<TESTriggerEnterEvent>

// BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043ce40(BSTEventSinkTESTriggerEnterEventPtrArray& array, BSTEventSinkTESTriggerEnterEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTriggerEnterEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043ce40

// @f4 0x14043ce90
namespace f4m_14043ce90 {
struct BSTEventSinkTESTriggerEvent;  // BSTEventSink<TESTriggerEvent>

// BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTriggerEvent>*, BSTEventSink<TESTriggerEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTriggerEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTriggerEvent* a, const BSTEventSinkTESTriggerEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043ce90(BSTEventSinkTESTriggerEventPtrArray& array, BSTEventSinkTESTriggerEvent*& key, uint32_t start, BSTEventSinkTESTriggerEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTriggerEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043ce90

// @f4 0x14043cee0
namespace f4m_14043cee0 {
struct BSTEventSinkTESTriggerEvent;  // BSTEventSink<TESTriggerEvent>

// BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043cee0(BSTEventSinkTESTriggerEventPtrArray& array, BSTEventSinkTESTriggerEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTriggerEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043cee0

// @f4 0x14043cf30
namespace f4m_14043cf30 {
struct BSTEventSinkTESTriggerLeaveEvent;  // BSTEventSink<TESTriggerLeaveEvent>

// BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerLeaveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTriggerLeaveEvent>*, BSTEventSink<TESTriggerLeaveEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTriggerLeaveEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTriggerLeaveEvent* a, const BSTEventSinkTESTriggerLeaveEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043cf30(BSTEventSinkTESTriggerLeaveEventPtrArray& array, BSTEventSinkTESTriggerLeaveEvent*& key, uint32_t start, BSTEventSinkTESTriggerLeaveEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTriggerLeaveEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043cf30

// @f4 0x14043cf80
namespace f4m_14043cf80 {
struct BSTEventSinkTESTriggerLeaveEvent;  // BSTEventSink<TESTriggerLeaveEvent>

// BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerLeaveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043cf80(BSTEventSinkTESTriggerLeaveEventPtrArray& array, BSTEventSinkTESTriggerLeaveEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTriggerLeaveEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043cf80

// @f4 0x14043cfd0
namespace f4m_14043cfd0 {
struct BSTEventSinkTESUniqueIDChangeEvent;  // BSTEventSink<TESUniqueIDChangeEvent>

// BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESUniqueIDChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESUniqueIDChangeEvent>*, BSTEventSink<TESUniqueIDChangeEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESUniqueIDChangeEventEqualFunctor {
    bool operator()(const BSTEventSinkTESUniqueIDChangeEvent* a, const BSTEventSinkTESUniqueIDChangeEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043cfd0(BSTEventSinkTESUniqueIDChangeEventPtrArray& array, BSTEventSinkTESUniqueIDChangeEvent*& key, uint32_t start, BSTEventSinkTESUniqueIDChangeEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESUniqueIDChangeEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043cfd0

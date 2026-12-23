// src/f4staging/f4blk_140440000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140440030
namespace f4m_140440030 {
struct BSTEventSinkTESQuestStageEvent;  // BSTEventSink<TESQuestStageEvent>

// BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140440030(BSTEventSinkTESQuestStageEventPtrArray& array, BSTEventSinkTESQuestStageEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestStageEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440030

// @f4 0x140440090
namespace f4m_140440090 {
struct BSTEventSinkTESQuestStageItemDoneEvent;  // BSTEventSink<TESQuestStageItemDoneEvent>

// BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageItemDoneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTEventSink<TESQuestStageItemDoneEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestStageItemDoneEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestStageItemDoneEvent* a, const BSTEventSinkTESQuestStageItemDoneEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140440090(BSTEventSinkTESQuestStageItemDoneEventPtrArray& array, BSTEventSinkTESQuestStageItemDoneEvent*& key, BSTEventSinkTESQuestStageItemDoneEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESQuestStageItemDoneEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440090

// @f4 0x1404400f0
namespace f4m_1404400f0 {
struct BSTEventSinkTESQuestStageItemDoneEvent;  // BSTEventSink<TESQuestStageItemDoneEvent>

// BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageItemDoneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_1404400f0(BSTEventSinkTESQuestStageItemDoneEventPtrArray& array, BSTEventSinkTESQuestStageItemDoneEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestStageItemDoneEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1404400f0

// @f4 0x140440150
namespace f4m_140440150 {
struct BSTEventSinkTESQuestStartStopEvent;  // BSTEventSink<TESQuestStartStopEvent>

// BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStartStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestStartStopEvent>*, BSTEventSink<TESQuestStartStopEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestStartStopEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestStartStopEvent* a, const BSTEventSinkTESQuestStartStopEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140440150(BSTEventSinkTESQuestStartStopEventPtrArray& array, BSTEventSinkTESQuestStartStopEvent*& key, BSTEventSinkTESQuestStartStopEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESQuestStartStopEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440150

// @f4 0x1404401b0
namespace f4m_1404401b0 {
struct BSTEventSinkTESQuestStartStopEvent;  // BSTEventSink<TESQuestStartStopEvent>

// BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStartStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_1404401b0(BSTEventSinkTESQuestStartStopEventPtrArray& array, BSTEventSinkTESQuestStartStopEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestStartStopEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1404401b0

// @f4 0x140440210
namespace f4m_140440210 {
struct BSTEventSinkTESResetEvent;  // BSTEventSink<TESResetEvent>

// BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESResetEvent>*, BSTEventSink<TESResetEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESResetEventEqualFunctor {
    bool operator()(const BSTEventSinkTESResetEvent* a, const BSTEventSinkTESResetEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140440210(BSTEventSinkTESResetEventPtrArray& array, BSTEventSinkTESResetEvent*& key, BSTEventSinkTESResetEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESResetEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440210

// @f4 0x140440270
namespace f4m_140440270 {
struct BSTEventSinkTESResetEvent;  // BSTEventSink<TESResetEvent>

// BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140440270(BSTEventSinkTESResetEventPtrArray& array, BSTEventSinkTESResetEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESResetEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440270

// @f4 0x1404402d0
namespace f4m_1404402d0 {
struct ArrayAlloc {  // src: reasoned
    uint64_t* data;
    uint32_t capacity;
};

struct PtrArray {  // src: reasoned
    ArrayAlloc alloc;
    uint32_t count;

    bool FUN_1404402d0(const uint64_t& item) const;  // src: reasoned
};

bool PtrArray::FUN_1404402d0(const uint64_t& item) const {
    int32_t found = -1;
    uint32_t countVal = count;
    for (uint32_t i = 0; i < countVal && found == -1; ++i) {
        if (alloc.data[i] == item) {
            found = static_cast<int32_t>(i);
        }
    }
    return found != -1;
}
}   // namespace f4m_1404402d0

// @f4 0x140440330
namespace f4m_140440330 {
struct BSTEventSinkTESResolveNPCTemplatesEvent;  // BSTEventSink<TESResolveNPCTemplatesEvent>

// BSTArray<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResolveNPCTemplatesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140440330(BSTEventSinkTESResolveNPCTemplatesEventPtrArray& array, BSTEventSinkTESResolveNPCTemplatesEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESResolveNPCTemplatesEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440330

// @f4 0x140440390
namespace f4m_140440390 {
struct BSTEventSinkTESSceneActionEvent;  // BSTEventSink<TESSceneActionEvent>

// BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneActionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSceneActionEvent>*, BSTEventSink<TESSceneActionEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSceneActionEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSceneActionEvent* a, const BSTEventSinkTESSceneActionEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140440390(BSTEventSinkTESSceneActionEventPtrArray& array, BSTEventSinkTESSceneActionEvent*& key, BSTEventSinkTESSceneActionEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSceneActionEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440390

// @f4 0x1404403f0
namespace f4m_1404403f0 {
struct BSTEventSinkTESSceneActionEvent;  // BSTEventSink<TESSceneActionEvent>

// BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneActionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_1404403f0(BSTEventSinkTESSceneActionEventPtrArray& array, BSTEventSinkTESSceneActionEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSceneActionEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1404403f0

// @f4 0x140440450
namespace f4m_140440450 {
struct BSTEventSinkTESSceneEvent;  // BSTEventSink<TESSceneEvent>

// BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSceneEvent>*, BSTEventSink<TESSceneEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSceneEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSceneEvent* a, const BSTEventSinkTESSceneEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140440450(BSTEventSinkTESSceneEventPtrArray& array, BSTEventSinkTESSceneEvent*& key, BSTEventSinkTESSceneEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSceneEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440450

// @f4 0x1404404b0
namespace f4m_1404404b0 {
struct BSTEventSinkTESSceneEvent;  // BSTEventSink<TESSceneEvent>

// BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_1404404b0(BSTEventSinkTESSceneEventPtrArray& array, BSTEventSinkTESSceneEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSceneEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1404404b0

// @f4 0x140440510
namespace f4m_140440510 {
struct BSTEventSinkTESScenePhaseEvent;  // BSTEventSink<TESScenePhaseEvent>

// BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESScenePhaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESScenePhaseEvent>*, BSTEventSink<TESScenePhaseEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESScenePhaseEventEqualFunctor {
    bool operator()(const BSTEventSinkTESScenePhaseEvent* a, const BSTEventSinkTESScenePhaseEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140440510(BSTEventSinkTESScenePhaseEventPtrArray& array, BSTEventSinkTESScenePhaseEvent*& key, BSTEventSinkTESScenePhaseEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESScenePhaseEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440510

// @f4 0x140440570
namespace f4m_140440570 {
struct BSTEventSinkTESScenePhaseEvent;  // BSTEventSink<TESScenePhaseEvent>

// BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESScenePhaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140440570(BSTEventSinkTESScenePhaseEventPtrArray& array, BSTEventSinkTESScenePhaseEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESScenePhaseEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440570

// @f4 0x1404405d0
namespace f4m_1404405d0 {
struct BSTEventSinkTESSellEvent;  // BSTEventSink<TESSellEvent>

// BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSellEvent>*, BSTEventSink<TESSellEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSellEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSellEvent* a, const BSTEventSinkTESSellEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_1404405d0(BSTEventSinkTESSellEventPtrArray& array, BSTEventSinkTESSellEvent*& key, BSTEventSinkTESSellEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSellEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1404405d0

// @f4 0x140440630
namespace f4m_140440630 {
struct BSTEventSinkTESSellEvent;  // BSTEventSink<TESSellEvent>

// BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140440630(BSTEventSinkTESSellEventPtrArray& array, BSTEventSinkTESSellEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSellEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440630

// @f4 0x140440690
namespace f4m_140440690 {
struct BSTEventSinkTESSleepStartEvent;  // BSTEventSink<TESSleepStartEvent>

// BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSleepStartEvent>*, BSTEventSink<TESSleepStartEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSleepStartEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSleepStartEvent* a, const BSTEventSinkTESSleepStartEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140440690(BSTEventSinkTESSleepStartEventPtrArray& array, BSTEventSinkTESSleepStartEvent*& key, BSTEventSinkTESSleepStartEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSleepStartEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440690

// @f4 0x1404406f0
namespace f4m_1404406f0 {
struct BSTEventSinkTESSleepStartEvent;  // BSTEventSink<TESSleepStartEvent>

// BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_1404406f0(BSTEventSinkTESSleepStartEventPtrArray& array, BSTEventSinkTESSleepStartEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSleepStartEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1404406f0

// @f4 0x140440750
namespace f4m_140440750 {
struct BSTEventSinkTESSleepStopEvent;  // BSTEventSink<TESSleepStopEvent>

// BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSleepStopEvent>*, BSTEventSink<TESSleepStopEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSleepStopEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSleepStopEvent* a, const BSTEventSinkTESSleepStopEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140440750(BSTEventSinkTESSleepStopEventPtrArray& array, BSTEventSinkTESSleepStopEvent*& key, BSTEventSinkTESSleepStopEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSleepStopEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440750

// @f4 0x1404407b0
namespace f4m_1404407b0 {
struct BSTEventSinkTESSleepStopEvent;  // BSTEventSink<TESSleepStopEvent>

// BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_1404407b0(BSTEventSinkTESSleepStopEventPtrArray& array, BSTEventSinkTESSleepStopEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSleepStopEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1404407b0

// @f4 0x140440810
namespace f4m_140440810 {
struct BSTEventSinkTESSpellCastEvent;  // BSTEventSink<TESSpellCastEvent>

// BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSpellCastEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSpellCastEvent>*, BSTEventSink<TESSpellCastEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSpellCastEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSpellCastEvent* a, const BSTEventSinkTESSpellCastEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140440810(BSTEventSinkTESSpellCastEventPtrArray& array, BSTEventSinkTESSpellCastEvent*& key, BSTEventSinkTESSpellCastEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSpellCastEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440810

// @f4 0x140440870
namespace f4m_140440870 {
struct BSTEventSinkTESSpellCastEvent;  // BSTEventSink<TESSpellCastEvent>

// BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSpellCastEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140440870(BSTEventSinkTESSpellCastEventPtrArray& array, BSTEventSinkTESSpellCastEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSpellCastEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440870

// @f4 0x1404408d0
namespace f4m_1404408d0 {
struct BSTEventSinkTESSwitchRaceCompleteEvent;  // BSTEventSink<TESSwitchRaceCompleteEvent>

// BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSwitchRaceCompleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTEventSink<TESSwitchRaceCompleteEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSwitchRaceCompleteEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSwitchRaceCompleteEvent* a, const BSTEventSinkTESSwitchRaceCompleteEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_1404408d0(BSTEventSinkTESSwitchRaceCompleteEventPtrArray& array, BSTEventSinkTESSwitchRaceCompleteEvent*& key, BSTEventSinkTESSwitchRaceCompleteEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSwitchRaceCompleteEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1404408d0

// @f4 0x140440930
namespace f4m_140440930 {
struct BSTEventSinkTESSwitchRaceCompleteEvent;  // BSTEventSink<TESSwitchRaceCompleteEvent>

// BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSwitchRaceCompleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140440930(BSTEventSinkTESSwitchRaceCompleteEventPtrArray& array, BSTEventSinkTESSwitchRaceCompleteEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSwitchRaceCompleteEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440930

// @f4 0x140440990
namespace f4m_140440990 {
struct BSTEventSinkTESTopicInfoEvent;  // BSTEventSink<TESTopicInfoEvent>

// BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTopicInfoEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTopicInfoEvent>*, BSTEventSink<TESTopicInfoEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTopicInfoEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTopicInfoEvent* a, const BSTEventSinkTESTopicInfoEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140440990(BSTEventSinkTESTopicInfoEventPtrArray& array, BSTEventSinkTESTopicInfoEvent*& key, BSTEventSinkTESTopicInfoEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTopicInfoEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440990

// @f4 0x1404409f0
namespace f4m_1404409f0 {
struct BSTEventSinkTESTopicInfoEvent;  // BSTEventSink<TESTopicInfoEvent>

// BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTopicInfoEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_1404409f0(BSTEventSinkTESTopicInfoEventPtrArray& array, BSTEventSinkTESTopicInfoEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTopicInfoEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1404409f0

// @f4 0x140440a50
namespace f4m_140440a50 {
struct BSTEventSinkTESTrackedStatsEvent;  // BSTEventSink<TESTrackedStatsEvent>

// BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrackedStatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTrackedStatsEvent>*, BSTEventSink<TESTrackedStatsEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTrackedStatsEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTrackedStatsEvent* a, const BSTEventSinkTESTrackedStatsEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140440a50(BSTEventSinkTESTrackedStatsEventPtrArray& array, BSTEventSinkTESTrackedStatsEvent*& key, BSTEventSinkTESTrackedStatsEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTrackedStatsEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440a50

// @f4 0x140440ab0
namespace f4m_140440ab0 {
struct BSTEventSinkTESTrackedStatsEvent;  // BSTEventSink<TESTrackedStatsEvent>

// BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrackedStatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140440ab0(BSTEventSinkTESTrackedStatsEventPtrArray& array, BSTEventSinkTESTrackedStatsEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTrackedStatsEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440ab0

// @f4 0x140440b10
namespace f4m_140440b10 {
struct BSTEventSinkTESTrapHitEvent;  // BSTEventSink<TESTrapHitEvent>

// BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrapHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTrapHitEvent>*, BSTEventSink<TESTrapHitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTrapHitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTrapHitEvent* a, const BSTEventSinkTESTrapHitEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140440b10(BSTEventSinkTESTrapHitEventPtrArray& array, BSTEventSinkTESTrapHitEvent*& key, BSTEventSinkTESTrapHitEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTrapHitEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440b10

// @f4 0x140440b70
namespace f4m_140440b70 {
struct BSTEventSinkTESTrapHitEvent;  // BSTEventSink<TESTrapHitEvent>

// BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrapHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140440b70(BSTEventSinkTESTrapHitEventPtrArray& array, BSTEventSinkTESTrapHitEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTrapHitEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440b70

// @f4 0x140440bd0
namespace f4m_140440bd0 {
struct BSTEventSinkTESTriggerEnterEvent;  // BSTEventSink<TESTriggerEnterEvent>

// BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTriggerEnterEvent>*, BSTEventSink<TESTriggerEnterEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTriggerEnterEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTriggerEnterEvent* a, const BSTEventSinkTESTriggerEnterEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140440bd0(BSTEventSinkTESTriggerEnterEventPtrArray& array, BSTEventSinkTESTriggerEnterEvent*& key, BSTEventSinkTESTriggerEnterEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTriggerEnterEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440bd0

// @f4 0x140440c30
namespace f4m_140440c30 {
struct BSTEventSinkTESTriggerEnterEvent;  // BSTEventSink<TESTriggerEnterEvent>

// BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140440c30(BSTEventSinkTESTriggerEnterEventPtrArray& array, BSTEventSinkTESTriggerEnterEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTriggerEnterEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440c30

// @f4 0x140440c90
namespace f4m_140440c90 {
struct BSTEventSinkTESTriggerEvent;  // BSTEventSink<TESTriggerEvent>

// BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTriggerEvent>*, BSTEventSink<TESTriggerEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTriggerEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTriggerEvent* a, const BSTEventSinkTESTriggerEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140440c90(BSTEventSinkTESTriggerEventPtrArray& array, BSTEventSinkTESTriggerEvent*& key, BSTEventSinkTESTriggerEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTriggerEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440c90

// @f4 0x140440cf0
namespace f4m_140440cf0 {
struct BSTEventSinkTESTriggerEvent;  // BSTEventSink<TESTriggerEvent>

// BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140440cf0(BSTEventSinkTESTriggerEventPtrArray& array, BSTEventSinkTESTriggerEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTriggerEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440cf0

// @f4 0x140440d50
namespace f4m_140440d50 {
struct BSTEventSinkTESTriggerLeaveEvent;  // BSTEventSink<TESTriggerLeaveEvent>

// BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerLeaveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTriggerLeaveEvent>*, BSTEventSink<TESTriggerLeaveEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTriggerLeaveEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTriggerLeaveEvent* a, const BSTEventSinkTESTriggerLeaveEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140440d50(BSTEventSinkTESTriggerLeaveEventPtrArray& array, BSTEventSinkTESTriggerLeaveEvent*& key, BSTEventSinkTESTriggerLeaveEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTriggerLeaveEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440d50

// @f4 0x140440db0
namespace f4m_140440db0 {
struct BSTEventSinkTESTriggerLeaveEvent;  // BSTEventSink<TESTriggerLeaveEvent>

// BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerLeaveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140440db0(BSTEventSinkTESTriggerLeaveEventPtrArray& array, BSTEventSinkTESTriggerLeaveEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTriggerLeaveEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440db0

// @f4 0x140440e10
namespace f4m_140440e10 {
struct BSTEventSinkTESUniqueIDChangeEvent;  // BSTEventSink<TESUniqueIDChangeEvent>

// BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESUniqueIDChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESUniqueIDChangeEvent>*, BSTEventSink<TESUniqueIDChangeEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESUniqueIDChangeEventEqualFunctor {
    bool operator()(const BSTEventSinkTESUniqueIDChangeEvent* a, const BSTEventSinkTESUniqueIDChangeEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140440e10(BSTEventSinkTESUniqueIDChangeEventPtrArray& array, BSTEventSinkTESUniqueIDChangeEvent*& key, BSTEventSinkTESUniqueIDChangeEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESUniqueIDChangeEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440e10

// @f4 0x140440e70
namespace f4m_140440e70 {
struct BSTEventSinkTESUniqueIDChangeEvent;  // BSTEventSink<TESUniqueIDChangeEvent>

// BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESUniqueIDChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140440e70(BSTEventSinkTESUniqueIDChangeEventPtrArray& array, BSTEventSinkTESUniqueIDChangeEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESUniqueIDChangeEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440e70

// @f4 0x140440ed0
namespace f4m_140440ed0 {
struct BSTEventSinkTESWaitStartEvent;  // BSTEventSink<TESWaitStartEvent>

// BSTArray<BSTEventSink<TESWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESWaitStartEvent>*, BSTEventSink<TESWaitStartEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESWaitStartEventEqualFunctor {
    bool operator()(const BSTEventSinkTESWaitStartEvent* a, const BSTEventSinkTESWaitStartEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140440ed0(BSTEventSinkTESWaitStartEventPtrArray& array, BSTEventSinkTESWaitStartEvent*& key, BSTEventSinkTESWaitStartEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESWaitStartEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440ed0

// @f4 0x140440f30
namespace f4m_140440f30 {
struct BSTEventSinkTESWaitStartEvent;  // BSTEventSink<TESWaitStartEvent>

// BSTArray<BSTEventSink<TESWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140440f30(BSTEventSinkTESWaitStartEventPtrArray& array, BSTEventSinkTESWaitStartEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESWaitStartEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440f30

// @f4 0x140440f90
namespace f4m_140440f90 {
struct BSTEventSinkTESWaitStopEvent;  // BSTEventSink<TESWaitStopEvent>

// BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESWaitStopEvent>*, BSTEventSink<TESWaitStopEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESWaitStopEventEqualFunctor {
    bool operator()(const BSTEventSinkTESWaitStopEvent* a, const BSTEventSinkTESWaitStopEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140440f90(BSTEventSinkTESWaitStopEventPtrArray& array, BSTEventSinkTESWaitStopEvent*& key, BSTEventSinkTESWaitStopEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESWaitStopEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440f90

// @f4 0x140440ff0
namespace f4m_140440ff0 {
struct BSTEventSinkTESWaitStopEvent;  // BSTEventSink<TESWaitStopEvent>

// BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140440ff0(BSTEventSinkTESWaitStopEventPtrArray& array, BSTEventSinkTESWaitStopEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESWaitStopEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140440ff0

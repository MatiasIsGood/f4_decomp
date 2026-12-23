// src/f4staging/f4blk_140430000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14043b040
namespace f4m_14043b040 {
struct BSTEventSinkTESCommandModeGiveCommandEvent;  // BSTEventSink<TESCommandModeGiveCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeGiveCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043b040(BSTEventSinkTESCommandModeGiveCommandEventPtrArray& array, BSTEventSinkTESCommandModeGiveCommandEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCommandModeGiveCommandEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b040

// @f4 0x14043b090
namespace f4m_14043b090 {
struct BSTEventSinkTESConsciousnessEvent;  // BSTEventSink<TESConsciousnessEvent>

// BSTArray<BSTEventSink<TESConsciousnessEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESConsciousnessEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESConsciousnessEvent>*, BSTEventSink<TESConsciousnessEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESConsciousnessEventEqualFunctor {
    bool operator()(const BSTEventSinkTESConsciousnessEvent* a, const BSTEventSinkTESConsciousnessEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043b090(BSTEventSinkTESConsciousnessEventPtrArray& array, BSTEventSinkTESConsciousnessEvent*& key, uint32_t start, BSTEventSinkTESConsciousnessEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESConsciousnessEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b090

// @f4 0x14043b0e0
namespace f4m_14043b0e0 {
struct BSTEventSinkTESConsciousnessEvent;  // BSTEventSink<TESConsciousnessEvent>

// BSTArray<BSTEventSink<TESConsciousnessEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESConsciousnessEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043b0e0(BSTEventSinkTESConsciousnessEventPtrArray& array, BSTEventSinkTESConsciousnessEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESConsciousnessEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b0e0

// @f4 0x14043b130
namespace f4m_14043b130 {
struct BSTEventSinkTESContainerChangedEvent;  // BSTEventSink<TESContainerChangedEvent>

// BSTArray<BSTEventSink<TESContainerChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESContainerChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESContainerChangedEvent>*, BSTEventSink<TESContainerChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESContainerChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESContainerChangedEvent* a, const BSTEventSinkTESContainerChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043b130(BSTEventSinkTESContainerChangedEventPtrArray& array, BSTEventSinkTESContainerChangedEvent*& key, uint32_t start, BSTEventSinkTESContainerChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESContainerChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b130

// @f4 0x14043b180
namespace f4m_14043b180 {
struct BSTEventSinkTESContainerChangedEvent;  // BSTEventSink<TESContainerChangedEvent>

// BSTArray<BSTEventSink<TESContainerChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESContainerChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043b180(BSTEventSinkTESContainerChangedEventPtrArray& array, BSTEventSinkTESContainerChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESContainerChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b180

// @f4 0x14043b1d0
namespace f4m_14043b1d0 {
struct BSTEventSinkTESDeathEvent;  // BSTEventSink<TESDeathEvent>

// BSTArray<BSTEventSink<TESDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESDeathEvent>*, BSTEventSink<TESDeathEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESDeathEventEqualFunctor {
    bool operator()(const BSTEventSinkTESDeathEvent* a, const BSTEventSinkTESDeathEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043b1d0(BSTEventSinkTESDeathEventPtrArray& array, BSTEventSinkTESDeathEvent*& key, uint32_t start, BSTEventSinkTESDeathEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESDeathEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b1d0

// @f4 0x14043b220
namespace f4m_14043b220 {
struct BSTEventSinkTESDeathEvent;  // BSTEventSink<TESDeathEvent>

// BSTArray<BSTEventSink<TESDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043b220(BSTEventSinkTESDeathEventPtrArray& array, BSTEventSinkTESDeathEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESDeathEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b220

// @f4 0x14043b270
namespace f4m_14043b270 {
struct BSTEventSinkTESDeferredKillEvent;  // BSTEventSink<TESDeferredKillEvent>

// BSTArray<BSTEventSink<TESDeferredKillEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeferredKillEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESDeferredKillEvent>*, BSTEventSink<TESDeferredKillEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESDeferredKillEventEqualFunctor {
    bool operator()(const BSTEventSinkTESDeferredKillEvent* a, const BSTEventSinkTESDeferredKillEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043b270(BSTEventSinkTESDeferredKillEventPtrArray& array, BSTEventSinkTESDeferredKillEvent*& key, uint32_t start, BSTEventSinkTESDeferredKillEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESDeferredKillEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b270

// @f4 0x14043b2c0
namespace f4m_14043b2c0 {
struct BSTEventSinkTESDeferredKillEvent;  // BSTEventSink<TESDeferredKillEvent>

// BSTArray<BSTEventSink<TESDeferredKillEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeferredKillEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043b2c0(BSTEventSinkTESDeferredKillEventPtrArray& array, BSTEventSinkTESDeferredKillEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESDeferredKillEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b2c0

// @f4 0x14043b310
namespace f4m_14043b310 {
struct BSTEventSinkTESDestructionStageChangedEvent;  // BSTEventSink<TESDestructionStageChangedEvent>

// BSTArray<BSTEventSink<TESDestructionStageChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDestructionStageChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESDestructionStageChangedEvent>*, BSTEventSink<TESDestructionStageChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESDestructionStageChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESDestructionStageChangedEvent* a, const BSTEventSinkTESDestructionStageChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043b310(BSTEventSinkTESDestructionStageChangedEventPtrArray& array, BSTEventSinkTESDestructionStageChangedEvent*& key, uint32_t start, BSTEventSinkTESDestructionStageChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESDestructionStageChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b310

// @f4 0x14043b360
namespace f4m_14043b360 {
struct BSTEventSinkTESDestructionStageChangedEvent;  // BSTEventSink<TESDestructionStageChangedEvent>

// BSTArray<BSTEventSink<TESDestructionStageChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDestructionStageChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043b360(BSTEventSinkTESDestructionStageChangedEventPtrArray& array, BSTEventSinkTESDestructionStageChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESDestructionStageChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b360

// @f4 0x14043b3b0
namespace f4m_14043b3b0 {
struct BSTEventSinkTESEnterBleedoutEvent;  // BSTEventSink<TESEnterBleedoutEvent>

// BSTArray<BSTEventSink<TESEnterBleedoutEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterBleedoutEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEnterBleedoutEvent>*, BSTEventSink<TESEnterBleedoutEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEnterBleedoutEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEnterBleedoutEvent* a, const BSTEventSinkTESEnterBleedoutEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043b3b0(BSTEventSinkTESEnterBleedoutEventPtrArray& array, BSTEventSinkTESEnterBleedoutEvent*& key, uint32_t start, BSTEventSinkTESEnterBleedoutEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESEnterBleedoutEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b3b0

// @f4 0x14043b400
namespace f4m_14043b400 {
struct BSTEventSinkTESEnterBleedoutEvent;  // BSTEventSink<TESEnterBleedoutEvent>

// BSTArray<BSTEventSink<TESEnterBleedoutEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterBleedoutEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043b400(BSTEventSinkTESEnterBleedoutEventPtrArray& array, BSTEventSinkTESEnterBleedoutEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEnterBleedoutEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b400

// @f4 0x14043b450
namespace f4m_14043b450 {
struct BSTEventSinkTESEnterSneakingEvent;  // BSTEventSink<TESEnterSneakingEvent>

// BSTArray<BSTEventSink<TESEnterSneakingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterSneakingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEnterSneakingEvent>*, BSTEventSink<TESEnterSneakingEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEnterSneakingEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEnterSneakingEvent* a, const BSTEventSinkTESEnterSneakingEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043b450(BSTEventSinkTESEnterSneakingEventPtrArray& array, BSTEventSinkTESEnterSneakingEvent*& key, uint32_t start, BSTEventSinkTESEnterSneakingEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESEnterSneakingEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b450

// @f4 0x14043b4a0
namespace f4m_14043b4a0 {
struct BSTEventSinkTESEnterSneakingEvent;  // BSTEventSink<TESEnterSneakingEvent>

// BSTArray<BSTEventSink<TESEnterSneakingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterSneakingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043b4a0(BSTEventSinkTESEnterSneakingEventPtrArray& array, BSTEventSinkTESEnterSneakingEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEnterSneakingEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b4a0

// @f4 0x14043b4f0
namespace f4m_14043b4f0 {
struct BSTEventSinkTESEquipEvent;  // BSTEventSink<TESEquipEvent>

// BSTArray<BSTEventSink<TESEquipEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEquipEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEquipEvent>*, BSTEventSink<TESEquipEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEquipEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEquipEvent* a, const BSTEventSinkTESEquipEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043b4f0(BSTEventSinkTESEquipEventPtrArray& array, BSTEventSinkTESEquipEvent*& key, uint32_t start, BSTEventSinkTESEquipEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESEquipEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b4f0

// @f4 0x14043b540
namespace f4m_14043b540 {
struct BSTEventSinkTESEquipEvent;  // BSTEventSink<TESEquipEvent>

// BSTArray<BSTEventSink<TESEquipEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEquipEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043b540(BSTEventSinkTESEquipEventPtrArray& array, BSTEventSinkTESEquipEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEquipEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b540

// @f4 0x14043b590
namespace f4m_14043b590 {
struct BSTEventSinkTESEscortWaitStartEvent;  // BSTEventSink<TESEscortWaitStartEvent>

// BSTArray<BSTEventSink<TESEscortWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEscortWaitStartEvent>*, BSTEventSink<TESEscortWaitStartEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEscortWaitStartEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEscortWaitStartEvent* a, const BSTEventSinkTESEscortWaitStartEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043b590(BSTEventSinkTESEscortWaitStartEventPtrArray& array, BSTEventSinkTESEscortWaitStartEvent*& key, uint32_t start, BSTEventSinkTESEscortWaitStartEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESEscortWaitStartEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b590

// @f4 0x14043b5e0
namespace f4m_14043b5e0 {
struct BSTEventSinkTESEscortWaitStartEvent;  // BSTEventSink<TESEscortWaitStartEvent>

// BSTArray<BSTEventSink<TESEscortWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043b5e0(BSTEventSinkTESEscortWaitStartEventPtrArray& array, BSTEventSinkTESEscortWaitStartEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEscortWaitStartEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b5e0

// @f4 0x14043b630
namespace f4m_14043b630 {
struct BSTEventSinkTESEscortWaitStopEvent;  // BSTEventSink<TESEscortWaitStopEvent>

// BSTArray<BSTEventSink<TESEscortWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEscortWaitStopEvent>*, BSTEventSink<TESEscortWaitStopEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEscortWaitStopEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEscortWaitStopEvent* a, const BSTEventSinkTESEscortWaitStopEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043b630(BSTEventSinkTESEscortWaitStopEventPtrArray& array, BSTEventSinkTESEscortWaitStopEvent*& key, uint32_t start, BSTEventSinkTESEscortWaitStopEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESEscortWaitStopEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b630

// @f4 0x14043b680
namespace f4m_14043b680 {
struct BSTEventSinkTESEscortWaitStopEvent;  // BSTEventSink<TESEscortWaitStopEvent>

// BSTArray<BSTEventSink<TESEscortWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043b680(BSTEventSinkTESEscortWaitStopEventPtrArray& array, BSTEventSinkTESEscortWaitStopEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEscortWaitStopEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b680

// @f4 0x14043b6d0
namespace f4m_14043b6d0 {
struct BSTEventSinkTESExitFurnitureEvent;  // BSTEventSink<TESExitFurnitureEvent>

// BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESExitFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESExitFurnitureEvent>*, BSTEventSink<TESExitFurnitureEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESExitFurnitureEventEqualFunctor {
    bool operator()(const BSTEventSinkTESExitFurnitureEvent* a, const BSTEventSinkTESExitFurnitureEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043b6d0(BSTEventSinkTESExitFurnitureEventPtrArray& array, BSTEventSinkTESExitFurnitureEvent*& key, uint32_t start, BSTEventSinkTESExitFurnitureEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESExitFurnitureEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b6d0

// @f4 0x14043b720
namespace f4m_14043b720 {
struct BSTEventSinkTESExitFurnitureEvent;  // BSTEventSink<TESExitFurnitureEvent>

// BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESExitFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043b720(BSTEventSinkTESExitFurnitureEventPtrArray& array, BSTEventSinkTESExitFurnitureEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESExitFurnitureEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b720

// @f4 0x14043b770
namespace f4m_14043b770 {
struct BSTEventSinkTESFormDeleteEvent;  // BSTEventSink<TESFormDeleteEvent>

// BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormDeleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESFormDeleteEvent>*, BSTEventSink<TESFormDeleteEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESFormDeleteEventEqualFunctor {
    bool operator()(const BSTEventSinkTESFormDeleteEvent* a, const BSTEventSinkTESFormDeleteEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043b770(BSTEventSinkTESFormDeleteEventPtrArray& array, BSTEventSinkTESFormDeleteEvent*& key, uint32_t start, BSTEventSinkTESFormDeleteEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESFormDeleteEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b770

// @f4 0x14043b7c0
namespace f4m_14043b7c0 {
struct BSTEventSinkTESFormDeleteEvent;  // BSTEventSink<TESFormDeleteEvent>

// BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormDeleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043b7c0(BSTEventSinkTESFormDeleteEventPtrArray& array, BSTEventSinkTESFormDeleteEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESFormDeleteEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b7c0

// @f4 0x14043b810
namespace f4m_14043b810 {
struct BSTEventSinkTESFormIDRemapEvent;  // BSTEventSink<TESFormIDRemapEvent>

// BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormIDRemapEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESFormIDRemapEvent>*, BSTEventSink<TESFormIDRemapEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESFormIDRemapEventEqualFunctor {
    bool operator()(const BSTEventSinkTESFormIDRemapEvent* a, const BSTEventSinkTESFormIDRemapEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043b810(BSTEventSinkTESFormIDRemapEventPtrArray& array, BSTEventSinkTESFormIDRemapEvent*& key, uint32_t start, BSTEventSinkTESFormIDRemapEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESFormIDRemapEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b810

// @f4 0x14043b860
namespace f4m_14043b860 {
struct BSTEventSinkTESFormIDRemapEvent;  // BSTEventSink<TESFormIDRemapEvent>

// BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormIDRemapEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043b860(BSTEventSinkTESFormIDRemapEventPtrArray& array, BSTEventSinkTESFormIDRemapEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESFormIDRemapEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b860

// @f4 0x14043b8b0
namespace f4m_14043b8b0 {
struct BSTEventSinkTESFurnitureEvent;  // BSTEventSink<TESFurnitureEvent>

// BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESFurnitureEvent>*, BSTEventSink<TESFurnitureEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESFurnitureEventEqualFunctor {
    bool operator()(const BSTEventSinkTESFurnitureEvent* a, const BSTEventSinkTESFurnitureEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043b8b0(BSTEventSinkTESFurnitureEventPtrArray& array, BSTEventSinkTESFurnitureEvent*& key, uint32_t start, BSTEventSinkTESFurnitureEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESFurnitureEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b8b0

// @f4 0x14043b900
namespace f4m_14043b900 {
struct BSTEventSinkTESFurnitureEvent;  // BSTEventSink<TESFurnitureEvent>

// BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043b900(BSTEventSinkTESFurnitureEventPtrArray& array, BSTEventSinkTESFurnitureEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESFurnitureEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b900

// @f4 0x14043b950
namespace f4m_14043b950 {
struct BSTEventSinkTESGrabReleaseEvent;  // BSTEventSink<TESGrabReleaseEvent>

// BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESGrabReleaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESGrabReleaseEvent>*, BSTEventSink<TESGrabReleaseEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESGrabReleaseEventEqualFunctor {
    bool operator()(const BSTEventSinkTESGrabReleaseEvent* a, const BSTEventSinkTESGrabReleaseEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043b950(BSTEventSinkTESGrabReleaseEventPtrArray& array, BSTEventSinkTESGrabReleaseEvent*& key, uint32_t start, BSTEventSinkTESGrabReleaseEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESGrabReleaseEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b950

// @f4 0x14043b9a0
namespace f4m_14043b9a0 {
struct BSTEventSinkTESGrabReleaseEvent;  // BSTEventSink<TESGrabReleaseEvent>

// BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESGrabReleaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043b9a0(BSTEventSinkTESGrabReleaseEventPtrArray& array, BSTEventSinkTESGrabReleaseEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESGrabReleaseEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b9a0

// @f4 0x14043b9f0
namespace f4m_14043b9f0 {
struct BSTEventSinkTESInitScriptEvent;  // BSTEventSink<TESInitScriptEvent>

// BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESInitScriptEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESInitScriptEvent>*, BSTEventSink<TESInitScriptEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESInitScriptEventEqualFunctor {
    bool operator()(const BSTEventSinkTESInitScriptEvent* a, const BSTEventSinkTESInitScriptEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043b9f0(BSTEventSinkTESInitScriptEventPtrArray& array, BSTEventSinkTESInitScriptEvent*& key, uint32_t start, BSTEventSinkTESInitScriptEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESInitScriptEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043b9f0

// @f4 0x14043ba40
namespace f4m_14043ba40 {
struct BSTEventSinkTESInitScriptEvent;  // BSTEventSink<TESInitScriptEvent>

// BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESInitScriptEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043ba40(BSTEventSinkTESInitScriptEventPtrArray& array, BSTEventSinkTESInitScriptEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESInitScriptEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043ba40

// @f4 0x14043ba90
namespace f4m_14043ba90 {
struct BSTEventSinkTESLimbCrippleEvent;  // BSTEventSink<TESLimbCrippleEvent>

// BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLimbCrippleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLimbCrippleEvent>*, BSTEventSink<TESLimbCrippleEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLimbCrippleEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLimbCrippleEvent* a, const BSTEventSinkTESLimbCrippleEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043ba90(BSTEventSinkTESLimbCrippleEventPtrArray& array, BSTEventSinkTESLimbCrippleEvent*& key, uint32_t start, BSTEventSinkTESLimbCrippleEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESLimbCrippleEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043ba90

// @f4 0x14043bae0
namespace f4m_14043bae0 {
struct BSTEventSinkTESLimbCrippleEvent;  // BSTEventSink<TESLimbCrippleEvent>

// BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLimbCrippleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043bae0(BSTEventSinkTESLimbCrippleEventPtrArray& array, BSTEventSinkTESLimbCrippleEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLimbCrippleEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043bae0

// @f4 0x14043bb30
namespace f4m_14043bb30 {
struct BSTEventSinkTESLoadGameEvent;  // BSTEventSink<TESLoadGameEvent>

// BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLoadGameEvent>*, BSTEventSink<TESLoadGameEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLoadGameEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLoadGameEvent* a, const BSTEventSinkTESLoadGameEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043bb30(BSTEventSinkTESLoadGameEventPtrArray& array, BSTEventSinkTESLoadGameEvent*& key, uint32_t start, BSTEventSinkTESLoadGameEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESLoadGameEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043bb30

// @f4 0x14043bb80
namespace f4m_14043bb80 {
struct BSTEventSinkTESLoadGameEvent;  // BSTEventSink<TESLoadGameEvent>

// BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043bb80(BSTEventSinkTESLoadGameEventPtrArray& array, BSTEventSinkTESLoadGameEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLoadGameEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043bb80

// @f4 0x14043bbd0
namespace f4m_14043bbd0 {
struct BSTEventSinkTESLocationClearedEvent;  // BSTEventSink<TESLocationClearedEvent>

// BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLocationClearedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLocationClearedEvent>*, BSTEventSink<TESLocationClearedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLocationClearedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLocationClearedEvent* a, const BSTEventSinkTESLocationClearedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043bbd0(BSTEventSinkTESLocationClearedEventPtrArray& array, BSTEventSinkTESLocationClearedEvent*& key, uint32_t start, BSTEventSinkTESLocationClearedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESLocationClearedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043bbd0

// @f4 0x14043bc20
namespace f4m_14043bc20 {
struct BSTEventSinkTESLocationClearedEvent;  // BSTEventSink<TESLocationClearedEvent>

// BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLocationClearedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043bc20(BSTEventSinkTESLocationClearedEventPtrArray& array, BSTEventSinkTESLocationClearedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLocationClearedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043bc20

// @f4 0x14043bc70
namespace f4m_14043bc70 {
struct BSTEventSinkTESLockChangedEvent;  // BSTEventSink<TESLockChangedEvent>

// BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLockChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLockChangedEvent>*, BSTEventSink<TESLockChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLockChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLockChangedEvent* a, const BSTEventSinkTESLockChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043bc70(BSTEventSinkTESLockChangedEventPtrArray& array, BSTEventSinkTESLockChangedEvent*& key, uint32_t start, BSTEventSinkTESLockChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESLockChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043bc70

// @f4 0x14043bcc0
namespace f4m_14043bcc0 {
struct BSTEventSinkTESLockChangedEvent;  // BSTEventSink<TESLockChangedEvent>

// BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLockChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043bcc0(BSTEventSinkTESLockChangedEventPtrArray& array, BSTEventSinkTESLockChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLockChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043bcc0

// @f4 0x14043bd10
namespace f4m_14043bd10 {
struct BSTEventSinkTESMagicEffectApplyEvent;  // BSTEventSink<TESMagicEffectApplyEvent>

// BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicEffectApplyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESMagicEffectApplyEvent>*, BSTEventSink<TESMagicEffectApplyEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESMagicEffectApplyEventEqualFunctor {
    bool operator()(const BSTEventSinkTESMagicEffectApplyEvent* a, const BSTEventSinkTESMagicEffectApplyEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043bd10(BSTEventSinkTESMagicEffectApplyEventPtrArray& array, BSTEventSinkTESMagicEffectApplyEvent*& key, uint32_t start, BSTEventSinkTESMagicEffectApplyEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESMagicEffectApplyEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043bd10

// @f4 0x14043bd60
namespace f4m_14043bd60 {
struct BSTEventSinkTESMagicEffectApplyEvent;  // BSTEventSink<TESMagicEffectApplyEvent>

// BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicEffectApplyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043bd60(BSTEventSinkTESMagicEffectApplyEventPtrArray& array, BSTEventSinkTESMagicEffectApplyEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESMagicEffectApplyEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043bd60

// @f4 0x14043bdb0
namespace f4m_14043bdb0 {
struct BSTEventSinkTESMagicWardHitEvent;  // BSTEventSink<TESMagicWardHitEvent>

// BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicWardHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESMagicWardHitEvent>*, BSTEventSink<TESMagicWardHitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESMagicWardHitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESMagicWardHitEvent* a, const BSTEventSinkTESMagicWardHitEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043bdb0(BSTEventSinkTESMagicWardHitEventPtrArray& array, BSTEventSinkTESMagicWardHitEvent*& key, uint32_t start, BSTEventSinkTESMagicWardHitEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESMagicWardHitEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043bdb0

// @f4 0x14043be00
namespace f4m_14043be00 {
struct BSTEventSinkTESMagicWardHitEvent;  // BSTEventSink<TESMagicWardHitEvent>

// BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicWardHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043be00(BSTEventSinkTESMagicWardHitEventPtrArray& array, BSTEventSinkTESMagicWardHitEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESMagicWardHitEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043be00

// @f4 0x14043be50
namespace f4m_14043be50 {
struct BSTEventSinkTESObjectLoadedEvent;  // BSTEventSink<TESObjectLoadedEvent>

// BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESObjectLoadedEvent>*, BSTEventSink<TESObjectLoadedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESObjectLoadedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESObjectLoadedEvent* a, const BSTEventSinkTESObjectLoadedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043be50(BSTEventSinkTESObjectLoadedEventPtrArray& array, BSTEventSinkTESObjectLoadedEvent*& key, uint32_t start, BSTEventSinkTESObjectLoadedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESObjectLoadedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043be50

// @f4 0x14043bea0
namespace f4m_14043bea0 {
struct BSTEventSinkTESObjectLoadedEvent;  // BSTEventSink<TESObjectLoadedEvent>

// BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043bea0(BSTEventSinkTESObjectLoadedEventPtrArray& array, BSTEventSinkTESObjectLoadedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESObjectLoadedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043bea0

// @f4 0x14043bef0
namespace f4m_14043bef0 {
struct BSTEventSinkTESObjectREFRTranslationEvent;  // BSTEventSink<TESObjectREFRTranslationEvent>

// BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectREFRTranslationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTEventSink<TESObjectREFRTranslationEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESObjectREFRTranslationEventEqualFunctor {
    bool operator()(const BSTEventSinkTESObjectREFRTranslationEvent* a, const BSTEventSinkTESObjectREFRTranslationEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043bef0(BSTEventSinkTESObjectREFRTranslationEventPtrArray& array, BSTEventSinkTESObjectREFRTranslationEvent*& key, uint32_t start, BSTEventSinkTESObjectREFRTranslationEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESObjectREFRTranslationEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043bef0

// @f4 0x14043bf40
namespace f4m_14043bf40 {
struct BSTEventSinkTESObjectREFRTranslationEvent;  // BSTEventSink<TESObjectREFRTranslationEvent>

// BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectREFRTranslationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043bf40(BSTEventSinkTESObjectREFRTranslationEventPtrArray& array, BSTEventSinkTESObjectREFRTranslationEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESObjectREFRTranslationEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043bf40

// @f4 0x14043bf90
namespace f4m_14043bf90 {
struct BSTEventSinkTESOnPCDialogueTargetEvent;  // BSTEventSink<TESOnPCDialogueTargetEvent>

// BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOnPCDialogueTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTEventSink<TESOnPCDialogueTargetEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESOnPCDialogueTargetEventEqualFunctor {
    bool operator()(const BSTEventSinkTESOnPCDialogueTargetEvent* a, const BSTEventSinkTESOnPCDialogueTargetEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043bf90(BSTEventSinkTESOnPCDialogueTargetEventPtrArray& array, BSTEventSinkTESOnPCDialogueTargetEvent*& key, uint32_t start, BSTEventSinkTESOnPCDialogueTargetEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESOnPCDialogueTargetEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043bf90

// @f4 0x14043bfe0
namespace f4m_14043bfe0 {
struct BSTEventSinkTESOnPCDialogueTargetEvent;  // BSTEventSink<TESOnPCDialogueTargetEvent>

// BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOnPCDialogueTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043bfe0(BSTEventSinkTESOnPCDialogueTargetEventPtrArray& array, BSTEventSinkTESOnPCDialogueTargetEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESOnPCDialogueTargetEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043bfe0

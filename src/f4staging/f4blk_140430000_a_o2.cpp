// src/f4staging/f4blk_140430000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14043a000
namespace f4m_14043a000 {
struct BSTEventSinkBGSLocationLoadedEvent;  // BSTEventSink<BGSLocationLoadedEvent>

// BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSLocationLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043a000(BSTEventSinkBGSLocationLoadedEventPtrArray& array, BSTEventSinkBGSLocationLoadedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSLocationLoadedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a000

// @f4 0x14043a050
namespace f4m_14043a050 {
struct BSTEventSinkBGSOnPlayerCompanionDismiss;  // BSTEventSink<BGSOnPlayerCompanionDismiss>

// BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCompanionDismissPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTEventSink<BGSOnPlayerCompanionDismiss>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerCompanionDismissEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerCompanionDismiss* a, const BSTEventSinkBGSOnPlayerCompanionDismiss* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043a050(BSTEventSinkBGSOnPlayerCompanionDismissPtrArray& array, BSTEventSinkBGSOnPlayerCompanionDismiss*& key, uint32_t start, BSTEventSinkBGSOnPlayerCompanionDismissEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerCompanionDismiss**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a050

// @f4 0x14043a0a0
namespace f4m_14043a0a0 {
struct BSTEventSinkBGSOnPlayerCompanionDismiss;  // BSTEventSink<BGSOnPlayerCompanionDismiss>

// BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCompanionDismissPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043a0a0(BSTEventSinkBGSOnPlayerCompanionDismissPtrArray& array, BSTEventSinkBGSOnPlayerCompanionDismiss*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerCompanionDismiss**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a0a0

// @f4 0x14043a0f0
namespace f4m_14043a0f0 {
struct BSTEventSinkBGSOnPlayerCreateRobotEvent;  // BSTEventSink<BGSOnPlayerCreateRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTEventSink<BGSOnPlayerCreateRobotEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerCreateRobotEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerCreateRobotEvent* a, const BSTEventSinkBGSOnPlayerCreateRobotEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043a0f0(BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray& array, BSTEventSinkBGSOnPlayerCreateRobotEvent*& key, uint32_t start, BSTEventSinkBGSOnPlayerCreateRobotEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerCreateRobotEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a0f0

// @f4 0x14043a140
namespace f4m_14043a140 {
struct BSTEventSinkBGSOnPlayerCreateRobotEvent;  // BSTEventSink<BGSOnPlayerCreateRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043a140(BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray& array, BSTEventSinkBGSOnPlayerCreateRobotEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerCreateRobotEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a140

// @f4 0x14043a190
namespace f4m_14043a190 {
struct BSTEventSinkBGSOnPlayerEnterVertibirdEvent;  // BSTEventSink<BGSOnPlayerEnterVertibirdEvent>

// BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerEnterVertibirdEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerEnterVertibirdEvent* a, const BSTEventSinkBGSOnPlayerEnterVertibirdEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043a190(BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray& array, BSTEventSinkBGSOnPlayerEnterVertibirdEvent*& key, uint32_t start, BSTEventSinkBGSOnPlayerEnterVertibirdEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerEnterVertibirdEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a190

// @f4 0x14043a1e0
namespace f4m_14043a1e0 {
struct BSTEventSinkBGSOnPlayerEnterVertibirdEvent;  // BSTEventSink<BGSOnPlayerEnterVertibirdEvent>

// BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043a1e0(BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray& array, BSTEventSinkBGSOnPlayerEnterVertibirdEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerEnterVertibirdEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a1e0

// @f4 0x14043a230
namespace f4m_14043a230 {
struct BSTEventSinkBGSOnPlayerFallLongDistances;  // BSTEventSink<BGSOnPlayerFallLongDistances>

// BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTEventSink<BGSOnPlayerFallLongDistances>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerFallLongDistancesEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerFallLongDistances* a, const BSTEventSinkBGSOnPlayerFallLongDistances* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043a230(BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray& array, BSTEventSinkBGSOnPlayerFallLongDistances*& key, uint32_t start, BSTEventSinkBGSOnPlayerFallLongDistancesEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerFallLongDistances**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a230

// @f4 0x14043a280
namespace f4m_14043a280 {
struct BSTEventSinkBGSOnPlayerFallLongDistances;  // BSTEventSink<BGSOnPlayerFallLongDistances>

// BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043a280(BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray& array, BSTEventSinkBGSOnPlayerFallLongDistances*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerFallLongDistances**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a280

// @f4 0x14043a2d0
namespace f4m_14043a2d0 {
struct BSTEventSinkBGSOnPlayerFireWeaponEvent;  // BSTEventSink<BGSOnPlayerFireWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTEventSink<BGSOnPlayerFireWeaponEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerFireWeaponEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerFireWeaponEvent* a, const BSTEventSinkBGSOnPlayerFireWeaponEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043a2d0(BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray& array, BSTEventSinkBGSOnPlayerFireWeaponEvent*& key, uint32_t start, BSTEventSinkBGSOnPlayerFireWeaponEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerFireWeaponEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a2d0

// @f4 0x14043a320
namespace f4m_14043a320 {
struct BSTEventSinkBGSOnPlayerFireWeaponEvent;  // BSTEventSink<BGSOnPlayerFireWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043a320(BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray& array, BSTEventSinkBGSOnPlayerFireWeaponEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerFireWeaponEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a320

// @f4 0x14043a370
namespace f4m_14043a370 {
struct BSTEventSinkBGSOnPlayerHealTeammateEvent;  // BSTEventSink<BGSOnPlayerHealTeammateEvent>

// BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTEventSink<BGSOnPlayerHealTeammateEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerHealTeammateEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerHealTeammateEvent* a, const BSTEventSinkBGSOnPlayerHealTeammateEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043a370(BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray& array, BSTEventSinkBGSOnPlayerHealTeammateEvent*& key, uint32_t start, BSTEventSinkBGSOnPlayerHealTeammateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerHealTeammateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a370

// @f4 0x14043a3c0
namespace f4m_14043a3c0 {
struct BSTEventSinkBGSOnPlayerHealTeammateEvent;  // BSTEventSink<BGSOnPlayerHealTeammateEvent>

// BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043a3c0(BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray& array, BSTEventSinkBGSOnPlayerHealTeammateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerHealTeammateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a3c0

// @f4 0x14043a410
namespace f4m_14043a410 {
struct BSTEventSinkBGSOnPlayerModArmorWeaponEvent;  // BSTEventSink<BGSOnPlayerModArmorWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerModArmorWeaponEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerModArmorWeaponEvent* a, const BSTEventSinkBGSOnPlayerModArmorWeaponEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043a410(BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray& array, BSTEventSinkBGSOnPlayerModArmorWeaponEvent*& key, uint32_t start, BSTEventSinkBGSOnPlayerModArmorWeaponEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerModArmorWeaponEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a410

// @f4 0x14043a460
namespace f4m_14043a460 {
struct BSTEventSinkBGSOnPlayerModArmorWeaponEvent;  // BSTEventSink<BGSOnPlayerModArmorWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043a460(BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray& array, BSTEventSinkBGSOnPlayerModArmorWeaponEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerModArmorWeaponEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a460

// @f4 0x14043a4b0
namespace f4m_14043a4b0 {
struct BSTEventSinkBGSOnPlayerModRobotEvent;  // BSTEventSink<BGSOnPlayerModRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTEventSink<BGSOnPlayerModRobotEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerModRobotEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerModRobotEvent* a, const BSTEventSinkBGSOnPlayerModRobotEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043a4b0(BSTEventSinkBGSOnPlayerModRobotEventPtrArray& array, BSTEventSinkBGSOnPlayerModRobotEvent*& key, uint32_t start, BSTEventSinkBGSOnPlayerModRobotEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerModRobotEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a4b0

// @f4 0x14043a500
namespace f4m_14043a500 {
struct BSTEventSinkBGSOnPlayerModRobotEvent;  // BSTEventSink<BGSOnPlayerModRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043a500(BSTEventSinkBGSOnPlayerModRobotEventPtrArray& array, BSTEventSinkBGSOnPlayerModRobotEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerModRobotEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a500

// @f4 0x14043a550
namespace f4m_14043a550 {
struct BSTEventSinkBGSOnPlayerSwimmingEvent;  // BSTEventSink<BGSOnPlayerSwimmingEvent>

// BSTArray<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerSwimmingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTEventSink<BGSOnPlayerSwimmingEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerSwimmingEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerSwimmingEvent* a, const BSTEventSinkBGSOnPlayerSwimmingEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043a550(BSTEventSinkBGSOnPlayerSwimmingEventPtrArray& array, BSTEventSinkBGSOnPlayerSwimmingEvent*& key, uint32_t start, BSTEventSinkBGSOnPlayerSwimmingEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerSwimmingEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a550

// @f4 0x14043a5a0
namespace f4m_14043a5a0 {
struct BSTEventSinkBGSOnPlayerSwimmingEvent;  // BSTEventSink<BGSOnPlayerSwimmingEvent>

// BSTArray<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerSwimmingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043a5a0(BSTEventSinkBGSOnPlayerSwimmingEventPtrArray& array, BSTEventSinkBGSOnPlayerSwimmingEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerSwimmingEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a5a0

// @f4 0x14043a5f0
namespace f4m_14043a5f0 {
struct BSTEventSinkBGSOnPlayerUseWorkBenchEvent;  // BSTEventSink<BGSOnPlayerUseWorkBenchEvent>

// BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerUseWorkBenchEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerUseWorkBenchEvent* a, const BSTEventSinkBGSOnPlayerUseWorkBenchEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043a5f0(BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray& array, BSTEventSinkBGSOnPlayerUseWorkBenchEvent*& key, uint32_t start, BSTEventSinkBGSOnPlayerUseWorkBenchEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerUseWorkBenchEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a5f0

// @f4 0x14043a640
namespace f4m_14043a640 {
struct BSTEventSinkBGSOnPlayerUseWorkBenchEvent;  // BSTEventSink<BGSOnPlayerUseWorkBenchEvent>

// BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043a640(BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray& array, BSTEventSinkBGSOnPlayerUseWorkBenchEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerUseWorkBenchEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a640

// @f4 0x14043a690
namespace f4m_14043a690 {
struct BSTEventSinkBGSOnSpeechChallengeAvailable;  // BSTEventSink<BGSOnSpeechChallengeAvailable>

// BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTEventSink<BGSOnSpeechChallengeAvailable>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnSpeechChallengeAvailableEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnSpeechChallengeAvailable* a, const BSTEventSinkBGSOnSpeechChallengeAvailable* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043a690(BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray& array, BSTEventSinkBGSOnSpeechChallengeAvailable*& key, uint32_t start, BSTEventSinkBGSOnSpeechChallengeAvailableEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnSpeechChallengeAvailable**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a690

// @f4 0x14043a6e0
namespace f4m_14043a6e0 {
struct BSTEventSinkBGSOnSpeechChallengeAvailable;  // BSTEventSink<BGSOnSpeechChallengeAvailable>

// BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043a6e0(BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray& array, BSTEventSinkBGSOnSpeechChallengeAvailable*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnSpeechChallengeAvailable**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a6e0

// @f4 0x14043a730
namespace f4m_14043a730 {
struct BSTEventSinkBGSRadiationDamageEvent;  // BSTEventSink<BGSRadiationDamageEvent>

// BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSRadiationDamageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSRadiationDamageEvent>*, BSTEventSink<BGSRadiationDamageEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSRadiationDamageEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSRadiationDamageEvent* a, const BSTEventSinkBGSRadiationDamageEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043a730(BSTEventSinkBGSRadiationDamageEventPtrArray& array, BSTEventSinkBGSRadiationDamageEvent*& key, uint32_t start, BSTEventSinkBGSRadiationDamageEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSRadiationDamageEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a730

// @f4 0x14043a780
namespace f4m_14043a780 {
struct BSTEventSinkBGSRadiationDamageEvent;  // BSTEventSink<BGSRadiationDamageEvent>

// BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSRadiationDamageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043a780(BSTEventSinkBGSRadiationDamageEventPtrArray& array, BSTEventSinkBGSRadiationDamageEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSRadiationDamageEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a780

// @f4 0x14043a7d0
namespace f4m_14043a7d0 {
struct BSTEventSinkHolotapeChatterEvent;  // BSTEventSink<HolotapeChatterEvent>

// BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeChatterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HolotapeChatterEvent>*, BSTEventSink<HolotapeChatterEvent>*>: tells whether two items are the same.
struct BSTEventSinkHolotapeChatterEventEqualFunctor {
    bool operator()(const BSTEventSinkHolotapeChatterEvent* a, const BSTEventSinkHolotapeChatterEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043a7d0(BSTEventSinkHolotapeChatterEventPtrArray& array, BSTEventSinkHolotapeChatterEvent*& key, uint32_t start, BSTEventSinkHolotapeChatterEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkHolotapeChatterEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a7d0

// @f4 0x14043a820
namespace f4m_14043a820 {
struct BSTEventSinkHolotapeChatterEvent;  // BSTEventSink<HolotapeChatterEvent>

// BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeChatterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043a820(BSTEventSinkHolotapeChatterEventPtrArray& array, BSTEventSinkHolotapeChatterEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHolotapeChatterEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a820

// @f4 0x14043a870
namespace f4m_14043a870 {
struct BSTEventSinkHolotapePlayEvent;  // BSTEventSink<HolotapePlayEvent>

// BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapePlayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HolotapePlayEvent>*, BSTEventSink<HolotapePlayEvent>*>: tells whether two items are the same.
struct BSTEventSinkHolotapePlayEventEqualFunctor {
    bool operator()(const BSTEventSinkHolotapePlayEvent* a, const BSTEventSinkHolotapePlayEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043a870(BSTEventSinkHolotapePlayEventPtrArray& array, BSTEventSinkHolotapePlayEvent*& key, uint32_t start, BSTEventSinkHolotapePlayEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkHolotapePlayEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a870

// @f4 0x14043a8c0
namespace f4m_14043a8c0 {
struct BSTEventSinkHolotapePlayEvent;  // BSTEventSink<HolotapePlayEvent>

// BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapePlayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043a8c0(BSTEventSinkHolotapePlayEventPtrArray& array, BSTEventSinkHolotapePlayEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHolotapePlayEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a8c0

// @f4 0x14043a910
namespace f4m_14043a910 {
struct BSTEventSinkTESActivateEvent;  // BSTEventSink<TESActivateEvent>

// BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActivateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESActivateEvent>*, BSTEventSink<TESActivateEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESActivateEventEqualFunctor {
    bool operator()(const BSTEventSinkTESActivateEvent* a, const BSTEventSinkTESActivateEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043a910(BSTEventSinkTESActivateEventPtrArray& array, BSTEventSinkTESActivateEvent*& key, uint32_t start, BSTEventSinkTESActivateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESActivateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a910

// @f4 0x14043a960
namespace f4m_14043a960 {
struct BSTEventSinkTESActivateEvent;  // BSTEventSink<TESActivateEvent>

// BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActivateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043a960(BSTEventSinkTESActivateEventPtrArray& array, BSTEventSinkTESActivateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESActivateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a960

// @f4 0x14043a9b0
namespace f4m_14043a9b0 {
struct BSTEventSinkTESActiveEffectApplyRemoveEvent;  // BSTEventSink<TESActiveEffectApplyRemoveEvent>

// BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTEventSink<TESActiveEffectApplyRemoveEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESActiveEffectApplyRemoveEventEqualFunctor {
    bool operator()(const BSTEventSinkTESActiveEffectApplyRemoveEvent* a, const BSTEventSinkTESActiveEffectApplyRemoveEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043a9b0(BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray& array, BSTEventSinkTESActiveEffectApplyRemoveEvent*& key, uint32_t start, BSTEventSinkTESActiveEffectApplyRemoveEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESActiveEffectApplyRemoveEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043a9b0

// @f4 0x14043aa00
namespace f4m_14043aa00 {
struct BSTEventSinkTESActiveEffectApplyRemoveEvent;  // BSTEventSink<TESActiveEffectApplyRemoveEvent>

// BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043aa00(BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray& array, BSTEventSinkTESActiveEffectApplyRemoveEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESActiveEffectApplyRemoveEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043aa00

// @f4 0x14043aa50
namespace f4m_14043aa50 {
struct BSTEventSinkTESActorLocationChangeEvent;  // BSTEventSink<TESActorLocationChangeEvent>

// BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActorLocationChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESActorLocationChangeEvent>*, BSTEventSink<TESActorLocationChangeEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESActorLocationChangeEventEqualFunctor {
    bool operator()(const BSTEventSinkTESActorLocationChangeEvent* a, const BSTEventSinkTESActorLocationChangeEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043aa50(BSTEventSinkTESActorLocationChangeEventPtrArray& array, BSTEventSinkTESActorLocationChangeEvent*& key, uint32_t start, BSTEventSinkTESActorLocationChangeEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESActorLocationChangeEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043aa50

// @f4 0x14043aaa0
namespace f4m_14043aaa0 {
struct BSTEventSinkTESActorLocationChangeEvent;  // BSTEventSink<TESActorLocationChangeEvent>

// BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActorLocationChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043aaa0(BSTEventSinkTESActorLocationChangeEventPtrArray& array, BSTEventSinkTESActorLocationChangeEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESActorLocationChangeEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043aaa0

// @f4 0x14043aaf0
namespace f4m_14043aaf0 {
struct BSTEventSinkTESBookReadEvent;  // BSTEventSink<TESBookReadEvent>

// BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESBookReadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESBookReadEvent>*, BSTEventSink<TESBookReadEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESBookReadEventEqualFunctor {
    bool operator()(const BSTEventSinkTESBookReadEvent* a, const BSTEventSinkTESBookReadEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043aaf0(BSTEventSinkTESBookReadEventPtrArray& array, BSTEventSinkTESBookReadEvent*& key, uint32_t start, BSTEventSinkTESBookReadEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESBookReadEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043aaf0

// @f4 0x14043ab40
namespace f4m_14043ab40 {
struct BSTEventSinkTESBookReadEvent;  // BSTEventSink<TESBookReadEvent>

// BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESBookReadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043ab40(BSTEventSinkTESBookReadEventPtrArray& array, BSTEventSinkTESBookReadEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESBookReadEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043ab40

// @f4 0x14043ab90
namespace f4m_14043ab90 {
struct BSTEventSinkTESCellAttachDetachEvent;  // BSTEventSink<TESCellAttachDetachEvent>

// BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCellAttachDetachEvent>*, BSTEventSink<TESCellAttachDetachEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCellAttachDetachEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCellAttachDetachEvent* a, const BSTEventSinkTESCellAttachDetachEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043ab90(BSTEventSinkTESCellAttachDetachEventPtrArray& array, BSTEventSinkTESCellAttachDetachEvent*& key, uint32_t start, BSTEventSinkTESCellAttachDetachEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCellAttachDetachEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043ab90

// @f4 0x14043abe0
namespace f4m_14043abe0 {
struct BSTEventSinkTESCellAttachDetachEvent;  // BSTEventSink<TESCellAttachDetachEvent>

// BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043abe0(BSTEventSinkTESCellAttachDetachEventPtrArray& array, BSTEventSinkTESCellAttachDetachEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCellAttachDetachEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043abe0

// @f4 0x14043ac30
namespace f4m_14043ac30 {
struct BSTEventSinkTESCellFullyLoadedEvent;  // BSTEventSink<TESCellFullyLoadedEvent>

// BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellFullyLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCellFullyLoadedEvent>*, BSTEventSink<TESCellFullyLoadedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCellFullyLoadedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCellFullyLoadedEvent* a, const BSTEventSinkTESCellFullyLoadedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043ac30(BSTEventSinkTESCellFullyLoadedEventPtrArray& array, BSTEventSinkTESCellFullyLoadedEvent*& key, uint32_t start, BSTEventSinkTESCellFullyLoadedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCellFullyLoadedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043ac30

// @f4 0x14043ac80
namespace f4m_14043ac80 {
struct BSTEventSinkTESCellFullyLoadedEvent;  // BSTEventSink<TESCellFullyLoadedEvent>

// BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellFullyLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043ac80(BSTEventSinkTESCellFullyLoadedEventPtrArray& array, BSTEventSinkTESCellFullyLoadedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCellFullyLoadedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043ac80

// @f4 0x14043acd0
namespace f4m_14043acd0 {
struct BSTEventSinkTESCellReadyToApplyDecalsEvent;  // BSTEventSink<TESCellReadyToApplyDecalsEvent>

// BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTEventSink<TESCellReadyToApplyDecalsEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCellReadyToApplyDecalsEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCellReadyToApplyDecalsEvent* a, const BSTEventSinkTESCellReadyToApplyDecalsEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043acd0(BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray& array, BSTEventSinkTESCellReadyToApplyDecalsEvent*& key, uint32_t start, BSTEventSinkTESCellReadyToApplyDecalsEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCellReadyToApplyDecalsEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043acd0

// @f4 0x14043ad20
namespace f4m_14043ad20 {
struct BSTEventSinkTESCellReadyToApplyDecalsEvent;  // BSTEventSink<TESCellReadyToApplyDecalsEvent>

// BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043ad20(BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray& array, BSTEventSinkTESCellReadyToApplyDecalsEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCellReadyToApplyDecalsEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043ad20

// @f4 0x14043ad70
namespace f4m_14043ad70 {
struct BSTEventSinkTESCombatEvent;  // BSTEventSink<TESCombatEvent>

// BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCombatEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCombatEvent>*, BSTEventSink<TESCombatEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCombatEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCombatEvent* a, const BSTEventSinkTESCombatEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043ad70(BSTEventSinkTESCombatEventPtrArray& array, BSTEventSinkTESCombatEvent*& key, uint32_t start, BSTEventSinkTESCombatEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCombatEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043ad70

// @f4 0x14043adc0
namespace f4m_14043adc0 {
struct BSTEventSinkTESCombatEvent;  // BSTEventSink<TESCombatEvent>

// BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCombatEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043adc0(BSTEventSinkTESCombatEventPtrArray& array, BSTEventSinkTESCombatEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCombatEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043adc0

// @f4 0x14043ae10
namespace f4m_14043ae10 {
struct BSTEventSinkTESCommandModeCompleteCommandEvent;  // BSTEventSink<TESCommandModeCompleteCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeCompleteCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTEventSink<TESCommandModeCompleteCommandEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCommandModeCompleteCommandEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCommandModeCompleteCommandEvent* a, const BSTEventSinkTESCommandModeCompleteCommandEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043ae10(BSTEventSinkTESCommandModeCompleteCommandEventPtrArray& array, BSTEventSinkTESCommandModeCompleteCommandEvent*& key, uint32_t start, BSTEventSinkTESCommandModeCompleteCommandEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCommandModeCompleteCommandEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043ae10

// @f4 0x14043ae60
namespace f4m_14043ae60 {
struct BSTEventSinkTESCommandModeCompleteCommandEvent;  // BSTEventSink<TESCommandModeCompleteCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeCompleteCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043ae60(BSTEventSinkTESCommandModeCompleteCommandEventPtrArray& array, BSTEventSinkTESCommandModeCompleteCommandEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCommandModeCompleteCommandEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043ae60

// @f4 0x14043aeb0
namespace f4m_14043aeb0 {
struct BSTEventSinkTESCommandModeEnterEvent;  // BSTEventSink<TESCommandModeEnterEvent>

// BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCommandModeEnterEvent>*, BSTEventSink<TESCommandModeEnterEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCommandModeEnterEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCommandModeEnterEvent* a, const BSTEventSinkTESCommandModeEnterEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043aeb0(BSTEventSinkTESCommandModeEnterEventPtrArray& array, BSTEventSinkTESCommandModeEnterEvent*& key, uint32_t start, BSTEventSinkTESCommandModeEnterEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCommandModeEnterEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043aeb0

// @f4 0x14043af00
namespace f4m_14043af00 {
struct BSTEventSinkTESCommandModeEnterEvent;  // BSTEventSink<TESCommandModeEnterEvent>

// BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043af00(BSTEventSinkTESCommandModeEnterEventPtrArray& array, BSTEventSinkTESCommandModeEnterEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCommandModeEnterEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043af00

// @f4 0x14043af50
namespace f4m_14043af50 {
struct BSTEventSinkTESCommandModeExitEvent;  // BSTEventSink<TESCommandModeExitEvent>

// BSTArray<BSTEventSink<TESCommandModeExitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeExitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCommandModeExitEvent>*, BSTEventSink<TESCommandModeExitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCommandModeExitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCommandModeExitEvent* a, const BSTEventSinkTESCommandModeExitEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043af50(BSTEventSinkTESCommandModeExitEventPtrArray& array, BSTEventSinkTESCommandModeExitEvent*& key, uint32_t start, BSTEventSinkTESCommandModeExitEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCommandModeExitEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043af50

// @f4 0x14043afa0
namespace f4m_14043afa0 {
struct BSTEventSinkTESCommandModeExitEvent;  // BSTEventSink<TESCommandModeExitEvent>

// BSTArray<BSTEventSink<TESCommandModeExitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeExitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14043afa0(BSTEventSinkTESCommandModeExitEventPtrArray& array, BSTEventSinkTESCommandModeExitEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCommandModeExitEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043afa0

// @f4 0x14043aff0
namespace f4m_14043aff0 {
struct BSTEventSinkTESCommandModeGiveCommandEvent;  // BSTEventSink<TESCommandModeGiveCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeGiveCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTEventSink<TESCommandModeGiveCommandEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCommandModeGiveCommandEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCommandModeGiveCommandEvent* a, const BSTEventSinkTESCommandModeGiveCommandEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14043aff0(BSTEventSinkTESCommandModeGiveCommandEventPtrArray& array, BSTEventSinkTESCommandModeGiveCommandEvent*& key, uint32_t start, BSTEventSinkTESCommandModeGiveCommandEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCommandModeGiveCommandEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14043aff0

// src/f4staging/f4blk_140430000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14043f010
namespace f4m_14043f010 {
struct BSTEventSinkTESExitFurnitureEvent;  // BSTEventSink<TESExitFurnitureEvent>

// BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESExitFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESExitFurnitureEvent>*, BSTEventSink<TESExitFurnitureEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESExitFurnitureEventEqualFunctor {
    bool operator()(const BSTEventSinkTESExitFurnitureEvent* a, const BSTEventSinkTESExitFurnitureEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14043f010(BSTEventSinkTESExitFurnitureEventPtrArray& array, BSTEventSinkTESExitFurnitureEvent*& key, BSTEventSinkTESExitFurnitureEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESExitFurnitureEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f010

// @f4 0x14043f070
namespace f4m_14043f070 {
struct BSTEventSinkTESExitFurnitureEvent;  // BSTEventSink<TESExitFurnitureEvent>

// BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESExitFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14043f070(BSTEventSinkTESExitFurnitureEventPtrArray& array, BSTEventSinkTESExitFurnitureEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESExitFurnitureEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f070

// @f4 0x14043f0d0
namespace f4m_14043f0d0 {
struct BSTEventSinkTESFormDeleteEvent;  // BSTEventSink<TESFormDeleteEvent>

// BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormDeleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESFormDeleteEvent>*, BSTEventSink<TESFormDeleteEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESFormDeleteEventEqualFunctor {
    bool operator()(const BSTEventSinkTESFormDeleteEvent* a, const BSTEventSinkTESFormDeleteEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14043f0d0(BSTEventSinkTESFormDeleteEventPtrArray& array, BSTEventSinkTESFormDeleteEvent*& key, BSTEventSinkTESFormDeleteEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESFormDeleteEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f0d0

// @f4 0x14043f130
namespace f4m_14043f130 {
struct BSTEventSinkTESFormDeleteEvent;  // BSTEventSink<TESFormDeleteEvent>

// BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormDeleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14043f130(BSTEventSinkTESFormDeleteEventPtrArray& array, BSTEventSinkTESFormDeleteEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESFormDeleteEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f130

// @f4 0x14043f190
namespace f4m_14043f190 {
struct BSTEventSinkTESFormIDRemapEvent;  // BSTEventSink<TESFormIDRemapEvent>

// BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormIDRemapEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESFormIDRemapEvent>*, BSTEventSink<TESFormIDRemapEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESFormIDRemapEventEqualFunctor {
    bool operator()(const BSTEventSinkTESFormIDRemapEvent* a, const BSTEventSinkTESFormIDRemapEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14043f190(BSTEventSinkTESFormIDRemapEventPtrArray& array, BSTEventSinkTESFormIDRemapEvent*& key, BSTEventSinkTESFormIDRemapEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESFormIDRemapEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f190

// @f4 0x14043f1f0
namespace f4m_14043f1f0 {
struct BSTEventSinkTESFormIDRemapEvent;  // BSTEventSink<TESFormIDRemapEvent>

// BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormIDRemapEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14043f1f0(BSTEventSinkTESFormIDRemapEventPtrArray& array, BSTEventSinkTESFormIDRemapEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESFormIDRemapEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f1f0

// @f4 0x14043f250
namespace f4m_14043f250 {
struct BSTEventSinkTESFurnitureEvent;  // BSTEventSink<TESFurnitureEvent>

// BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESFurnitureEvent>*, BSTEventSink<TESFurnitureEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESFurnitureEventEqualFunctor {
    bool operator()(const BSTEventSinkTESFurnitureEvent* a, const BSTEventSinkTESFurnitureEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14043f250(BSTEventSinkTESFurnitureEventPtrArray& array, BSTEventSinkTESFurnitureEvent*& key, BSTEventSinkTESFurnitureEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESFurnitureEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f250

// @f4 0x14043f2b0
namespace f4m_14043f2b0 {
struct BSTEventSinkTESFurnitureEvent;  // BSTEventSink<TESFurnitureEvent>

// BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14043f2b0(BSTEventSinkTESFurnitureEventPtrArray& array, BSTEventSinkTESFurnitureEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESFurnitureEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f2b0

// @f4 0x14043f310
namespace f4m_14043f310 {
struct BSTEventSinkTESGrabReleaseEvent;  // BSTEventSink<TESGrabReleaseEvent>

// BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESGrabReleaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESGrabReleaseEvent>*, BSTEventSink<TESGrabReleaseEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESGrabReleaseEventEqualFunctor {
    bool operator()(const BSTEventSinkTESGrabReleaseEvent* a, const BSTEventSinkTESGrabReleaseEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14043f310(BSTEventSinkTESGrabReleaseEventPtrArray& array, BSTEventSinkTESGrabReleaseEvent*& key, BSTEventSinkTESGrabReleaseEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESGrabReleaseEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f310

// @f4 0x14043f370
namespace f4m_14043f370 {
struct BSTEventSinkTESGrabReleaseEvent;  // BSTEventSink<TESGrabReleaseEvent>

// BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESGrabReleaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14043f370(BSTEventSinkTESGrabReleaseEventPtrArray& array, BSTEventSinkTESGrabReleaseEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESGrabReleaseEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f370

// @f4 0x14043f3d0
namespace f4m_14043f3d0 {
struct BSTEventSinkTESInitScriptEvent;  // BSTEventSink<TESInitScriptEvent>

// BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESInitScriptEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESInitScriptEvent>*, BSTEventSink<TESInitScriptEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESInitScriptEventEqualFunctor {
    bool operator()(const BSTEventSinkTESInitScriptEvent* a, const BSTEventSinkTESInitScriptEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14043f3d0(BSTEventSinkTESInitScriptEventPtrArray& array, BSTEventSinkTESInitScriptEvent*& key, BSTEventSinkTESInitScriptEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESInitScriptEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f3d0

// @f4 0x14043f430
namespace f4m_14043f430 {
struct BSTEventSinkTESInitScriptEvent;  // BSTEventSink<TESInitScriptEvent>

// BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESInitScriptEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14043f430(BSTEventSinkTESInitScriptEventPtrArray& array, BSTEventSinkTESInitScriptEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESInitScriptEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f430

// @f4 0x14043f490
namespace f4m_14043f490 {
struct BSTEventSinkTESLimbCrippleEvent;  // BSTEventSink<TESLimbCrippleEvent>

// BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLimbCrippleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLimbCrippleEvent>*, BSTEventSink<TESLimbCrippleEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLimbCrippleEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLimbCrippleEvent* a, const BSTEventSinkTESLimbCrippleEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14043f490(BSTEventSinkTESLimbCrippleEventPtrArray& array, BSTEventSinkTESLimbCrippleEvent*& key, BSTEventSinkTESLimbCrippleEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESLimbCrippleEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f490

// @f4 0x14043f4f0
namespace f4m_14043f4f0 {
struct BSTEventSinkTESLimbCrippleEvent;  // BSTEventSink<TESLimbCrippleEvent>

// BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLimbCrippleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14043f4f0(BSTEventSinkTESLimbCrippleEventPtrArray& array, BSTEventSinkTESLimbCrippleEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLimbCrippleEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f4f0

// @f4 0x14043f550
namespace f4m_14043f550 {
struct BSTEventSinkTESLoadGameEvent;  // BSTEventSink<TESLoadGameEvent>

// BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLoadGameEvent>*, BSTEventSink<TESLoadGameEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLoadGameEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLoadGameEvent* a, const BSTEventSinkTESLoadGameEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14043f550(BSTEventSinkTESLoadGameEventPtrArray& array, BSTEventSinkTESLoadGameEvent*& key, BSTEventSinkTESLoadGameEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESLoadGameEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f550

// @f4 0x14043f5b0
namespace f4m_14043f5b0 {
struct BSTEventSinkTESLoadGameEvent;  // BSTEventSink<TESLoadGameEvent>

// BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14043f5b0(BSTEventSinkTESLoadGameEventPtrArray& array, BSTEventSinkTESLoadGameEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLoadGameEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f5b0

// @f4 0x14043f610
namespace f4m_14043f610 {
struct BSTEventSinkTESLocationClearedEvent;  // BSTEventSink<TESLocationClearedEvent>

// BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLocationClearedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLocationClearedEvent>*, BSTEventSink<TESLocationClearedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLocationClearedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLocationClearedEvent* a, const BSTEventSinkTESLocationClearedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14043f610(BSTEventSinkTESLocationClearedEventPtrArray& array, BSTEventSinkTESLocationClearedEvent*& key, BSTEventSinkTESLocationClearedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESLocationClearedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f610

// @f4 0x14043f670
namespace f4m_14043f670 {
struct BSTEventSinkTESLocationClearedEvent;  // BSTEventSink<TESLocationClearedEvent>

// BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLocationClearedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14043f670(BSTEventSinkTESLocationClearedEventPtrArray& array, BSTEventSinkTESLocationClearedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLocationClearedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f670

// @f4 0x14043f6d0
namespace f4m_14043f6d0 {
struct BSTEventSinkTESLockChangedEvent;  // BSTEventSink<TESLockChangedEvent>

// BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLockChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLockChangedEvent>*, BSTEventSink<TESLockChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLockChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLockChangedEvent* a, const BSTEventSinkTESLockChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14043f6d0(BSTEventSinkTESLockChangedEventPtrArray& array, BSTEventSinkTESLockChangedEvent*& key, BSTEventSinkTESLockChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESLockChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f6d0

// @f4 0x14043f730
namespace f4m_14043f730 {
struct BSTEventSinkTESLockChangedEvent;  // BSTEventSink<TESLockChangedEvent>

// BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLockChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14043f730(BSTEventSinkTESLockChangedEventPtrArray& array, BSTEventSinkTESLockChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLockChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f730

// @f4 0x14043f790
namespace f4m_14043f790 {
struct BSTEventSinkTESMagicEffectApplyEvent;  // BSTEventSink<TESMagicEffectApplyEvent>

// BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicEffectApplyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESMagicEffectApplyEvent>*, BSTEventSink<TESMagicEffectApplyEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESMagicEffectApplyEventEqualFunctor {
    bool operator()(const BSTEventSinkTESMagicEffectApplyEvent* a, const BSTEventSinkTESMagicEffectApplyEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14043f790(BSTEventSinkTESMagicEffectApplyEventPtrArray& array, BSTEventSinkTESMagicEffectApplyEvent*& key, BSTEventSinkTESMagicEffectApplyEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESMagicEffectApplyEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f790

// @f4 0x14043f7f0
namespace f4m_14043f7f0 {
struct BSTEventSinkTESMagicEffectApplyEvent;  // BSTEventSink<TESMagicEffectApplyEvent>

// BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicEffectApplyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14043f7f0(BSTEventSinkTESMagicEffectApplyEventPtrArray& array, BSTEventSinkTESMagicEffectApplyEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESMagicEffectApplyEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f7f0

// @f4 0x14043f850
namespace f4m_14043f850 {
struct BSTEventSinkTESMagicWardHitEvent;  // BSTEventSink<TESMagicWardHitEvent>

// BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicWardHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESMagicWardHitEvent>*, BSTEventSink<TESMagicWardHitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESMagicWardHitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESMagicWardHitEvent* a, const BSTEventSinkTESMagicWardHitEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14043f850(BSTEventSinkTESMagicWardHitEventPtrArray& array, BSTEventSinkTESMagicWardHitEvent*& key, BSTEventSinkTESMagicWardHitEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESMagicWardHitEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f850

// @f4 0x14043f8b0
namespace f4m_14043f8b0 {
struct BSTEventSinkTESMagicWardHitEvent;  // BSTEventSink<TESMagicWardHitEvent>

// BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicWardHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14043f8b0(BSTEventSinkTESMagicWardHitEventPtrArray& array, BSTEventSinkTESMagicWardHitEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESMagicWardHitEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f8b0

// @f4 0x14043f910
namespace f4m_14043f910 {
struct BSTEventSinkTESObjectLoadedEvent;  // BSTEventSink<TESObjectLoadedEvent>

// BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESObjectLoadedEvent>*, BSTEventSink<TESObjectLoadedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESObjectLoadedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESObjectLoadedEvent* a, const BSTEventSinkTESObjectLoadedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14043f910(BSTEventSinkTESObjectLoadedEventPtrArray& array, BSTEventSinkTESObjectLoadedEvent*& key, BSTEventSinkTESObjectLoadedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESObjectLoadedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f910

// @f4 0x14043f970
namespace f4m_14043f970 {
struct BSTEventSinkTESObjectLoadedEvent;  // BSTEventSink<TESObjectLoadedEvent>

// BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14043f970(BSTEventSinkTESObjectLoadedEventPtrArray& array, BSTEventSinkTESObjectLoadedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESObjectLoadedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f970

// @f4 0x14043f9d0
namespace f4m_14043f9d0 {
struct BSTEventSinkTESObjectREFRTranslationEvent;  // BSTEventSink<TESObjectREFRTranslationEvent>

// BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectREFRTranslationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTEventSink<TESObjectREFRTranslationEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESObjectREFRTranslationEventEqualFunctor {
    bool operator()(const BSTEventSinkTESObjectREFRTranslationEvent* a, const BSTEventSinkTESObjectREFRTranslationEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14043f9d0(BSTEventSinkTESObjectREFRTranslationEventPtrArray& array, BSTEventSinkTESObjectREFRTranslationEvent*& key, BSTEventSinkTESObjectREFRTranslationEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESObjectREFRTranslationEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043f9d0

// @f4 0x14043fa30
namespace f4m_14043fa30 {
struct BSTEventSinkTESObjectREFRTranslationEvent;  // BSTEventSink<TESObjectREFRTranslationEvent>

// BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectREFRTranslationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14043fa30(BSTEventSinkTESObjectREFRTranslationEventPtrArray& array, BSTEventSinkTESObjectREFRTranslationEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESObjectREFRTranslationEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043fa30

// @f4 0x14043fa90
namespace f4m_14043fa90 {
struct BSTEventSinkTESOnPCDialogueTargetEvent;  // BSTEventSink<TESOnPCDialogueTargetEvent>

// BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOnPCDialogueTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTEventSink<TESOnPCDialogueTargetEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESOnPCDialogueTargetEventEqualFunctor {
    bool operator()(const BSTEventSinkTESOnPCDialogueTargetEvent* a, const BSTEventSinkTESOnPCDialogueTargetEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14043fa90(BSTEventSinkTESOnPCDialogueTargetEventPtrArray& array, BSTEventSinkTESOnPCDialogueTargetEvent*& key, BSTEventSinkTESOnPCDialogueTargetEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESOnPCDialogueTargetEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043fa90

// @f4 0x14043faf0
namespace f4m_14043faf0 {
struct BSTEventSinkTESOnPCDialogueTargetEvent;  // BSTEventSink<TESOnPCDialogueTargetEvent>

// BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOnPCDialogueTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14043faf0(BSTEventSinkTESOnPCDialogueTargetEventPtrArray& array, BSTEventSinkTESOnPCDialogueTargetEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESOnPCDialogueTargetEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043faf0

// @f4 0x14043fb50
namespace f4m_14043fb50 {
struct BSTEventSinkTESOpenCloseEvent;  // BSTEventSink<TESOpenCloseEvent>

// BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESOpenCloseEvent>*, BSTEventSink<TESOpenCloseEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESOpenCloseEventEqualFunctor {
    bool operator()(const BSTEventSinkTESOpenCloseEvent* a, const BSTEventSinkTESOpenCloseEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14043fb50(BSTEventSinkTESOpenCloseEventPtrArray& array, BSTEventSinkTESOpenCloseEvent*& key, BSTEventSinkTESOpenCloseEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESOpenCloseEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043fb50

// @f4 0x14043fbb0
namespace f4m_14043fbb0 {
struct BSTEventSinkTESOpenCloseEvent;  // BSTEventSink<TESOpenCloseEvent>

// BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14043fbb0(BSTEventSinkTESOpenCloseEventPtrArray& array, BSTEventSinkTESOpenCloseEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESOpenCloseEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043fbb0

// @f4 0x14043fc10
namespace f4m_14043fc10 {
struct BSTEventSinkTESPackageEvent;  // BSTEventSink<TESPackageEvent>

// BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPackageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPackageEvent>*, BSTEventSink<TESPackageEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPackageEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPackageEvent* a, const BSTEventSinkTESPackageEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14043fc10(BSTEventSinkTESPackageEventPtrArray& array, BSTEventSinkTESPackageEvent*& key, BSTEventSinkTESPackageEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESPackageEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043fc10

// @f4 0x14043fc70
namespace f4m_14043fc70 {
struct BSTEventSinkTESPackageEvent;  // BSTEventSink<TESPackageEvent>

// BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPackageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14043fc70(BSTEventSinkTESPackageEventPtrArray& array, BSTEventSinkTESPackageEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPackageEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043fc70

// @f4 0x14043fcd0
namespace f4m_14043fcd0 {
struct BSTEventSinkTESPerkEntryRunEvent;  // BSTEventSink<TESPerkEntryRunEvent>

// BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPerkEntryRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPerkEntryRunEvent>*, BSTEventSink<TESPerkEntryRunEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPerkEntryRunEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPerkEntryRunEvent* a, const BSTEventSinkTESPerkEntryRunEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14043fcd0(BSTEventSinkTESPerkEntryRunEventPtrArray& array, BSTEventSinkTESPerkEntryRunEvent*& key, BSTEventSinkTESPerkEntryRunEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESPerkEntryRunEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043fcd0

// @f4 0x14043fd30
namespace f4m_14043fd30 {
struct BSTEventSinkTESPerkEntryRunEvent;  // BSTEventSink<TESPerkEntryRunEvent>

// BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPerkEntryRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14043fd30(BSTEventSinkTESPerkEntryRunEventPtrArray& array, BSTEventSinkTESPerkEntryRunEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPerkEntryRunEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043fd30

// @f4 0x14043fd90
namespace f4m_14043fd90 {
struct BSTEventSinkTESPickNewIdleEvent;  // BSTEventSink<TESPickNewIdleEvent>

// BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickNewIdleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPickNewIdleEvent>*, BSTEventSink<TESPickNewIdleEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPickNewIdleEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPickNewIdleEvent* a, const BSTEventSinkTESPickNewIdleEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14043fd90(BSTEventSinkTESPickNewIdleEventPtrArray& array, BSTEventSinkTESPickNewIdleEvent*& key, BSTEventSinkTESPickNewIdleEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESPickNewIdleEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043fd90

// @f4 0x14043fdf0
namespace f4m_14043fdf0 {
struct BSTEventSinkTESPickNewIdleEvent;  // BSTEventSink<TESPickNewIdleEvent>

// BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickNewIdleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14043fdf0(BSTEventSinkTESPickNewIdleEventPtrArray& array, BSTEventSinkTESPickNewIdleEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPickNewIdleEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043fdf0

// @f4 0x14043fe50
namespace f4m_14043fe50 {
struct BSTEventSinkTESPickpocketFailedEvent;  // BSTEventSink<TESPickpocketFailedEvent>

// BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickpocketFailedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPickpocketFailedEvent>*, BSTEventSink<TESPickpocketFailedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPickpocketFailedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPickpocketFailedEvent* a, const BSTEventSinkTESPickpocketFailedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14043fe50(BSTEventSinkTESPickpocketFailedEventPtrArray& array, BSTEventSinkTESPickpocketFailedEvent*& key, BSTEventSinkTESPickpocketFailedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESPickpocketFailedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043fe50

// @f4 0x14043feb0
namespace f4m_14043feb0 {
struct BSTEventSinkTESPickpocketFailedEvent;  // BSTEventSink<TESPickpocketFailedEvent>

// BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickpocketFailedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14043feb0(BSTEventSinkTESPickpocketFailedEventPtrArray& array, BSTEventSinkTESPickpocketFailedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPickpocketFailedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043feb0

// @f4 0x14043ff10
namespace f4m_14043ff10 {
struct BSTEventSinkTESQuestInitEvent;  // BSTEventSink<TESQuestInitEvent>

// BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestInitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestInitEvent>*, BSTEventSink<TESQuestInitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestInitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestInitEvent* a, const BSTEventSinkTESQuestInitEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14043ff10(BSTEventSinkTESQuestInitEventPtrArray& array, BSTEventSinkTESQuestInitEvent*& key, BSTEventSinkTESQuestInitEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESQuestInitEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043ff10

// @f4 0x14043ff70
namespace f4m_14043ff70 {
struct BSTEventSinkTESQuestInitEvent;  // BSTEventSink<TESQuestInitEvent>

// BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestInitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14043ff70(BSTEventSinkTESQuestInitEventPtrArray& array, BSTEventSinkTESQuestInitEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestInitEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043ff70

// @f4 0x14043ffd0
namespace f4m_14043ffd0 {
struct BSTEventSinkTESQuestStageEvent;  // BSTEventSink<TESQuestStageEvent>

// BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestStageEvent>*, BSTEventSink<TESQuestStageEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestStageEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestStageEvent* a, const BSTEventSinkTESQuestStageEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14043ffd0(BSTEventSinkTESQuestStageEventPtrArray& array, BSTEventSinkTESQuestStageEvent*& key, BSTEventSinkTESQuestStageEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESQuestStageEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14043ffd0

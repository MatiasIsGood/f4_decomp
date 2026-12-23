// src/f4staging/f4blk_140a90000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140a99050
namespace f4m_140a99050 {
struct BSTEventSinkInvInterfaceStateChangeEvent;  // BSTEventSink<InvInterfaceStateChangeEvent>

// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvInterfaceStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkInvInterfaceStateChangeEventPtrArray& array, BSTEventSinkInvInterfaceStateChangeEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInvInterfaceStateChangeEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99050

// @f4 0x140a990b0
namespace f4m_140a990b0 {
struct BSTEventSinkOpenContainerMenuEventData;  // BSTEventSink<OpenContainerMenuEventData>

// BSTArray<BSTEventSink<OpenContainerMenuEventData>*, BSTArrayHeapAllocator>
struct BSTEventSinkOpenContainerMenuEventDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<OpenContainerMenuEventData>*, BSTEventSink<OpenContainerMenuEventData>*>: tells whether two items are the same.
struct BSTEventSinkOpenContainerMenuEventDataEqualFunctor {
    bool operator()(const BSTEventSinkOpenContainerMenuEventData* a, const BSTEventSinkOpenContainerMenuEventData* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkOpenContainerMenuEventDataPtrArray& array, BSTEventSinkOpenContainerMenuEventData*& key, BSTEventSinkOpenContainerMenuEventDataEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkOpenContainerMenuEventData**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a990b0

// @f4 0x140a99110
namespace f4m_140a99110 {
struct BSTEventSinkOpenContainerMenuEventData;  // BSTEventSink<OpenContainerMenuEventData>

// BSTArray<BSTEventSink<OpenContainerMenuEventData>*, BSTArrayHeapAllocator>
struct BSTEventSinkOpenContainerMenuEventDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkOpenContainerMenuEventDataPtrArray& array, BSTEventSinkOpenContainerMenuEventData*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkOpenContainerMenuEventData**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99110

// @f4 0x140a99170
namespace f4m_140a99170 {
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent;  // BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*, BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent* a, const BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray& array, BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent*& key, BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99170

// @f4 0x140a991d0
namespace f4m_140a991d0 {
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent;  // BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray& array, BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a991d0

// @f4 0x140a99230
namespace f4m_140a99230 {
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent;  // BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*, BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent* a, const BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray& array, BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent*& key, BSTEventSinkBSTValueRequestEventIsPipboyActiveEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99230

// @f4 0x140a99290
namespace f4m_140a99290 {
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent;  // BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray& array, BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99290

// @f4 0x140a992f0
namespace f4m_140a992f0 {
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent;  // BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*, BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent* a, const BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray& array, BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent*& key, BSTEventSinkBSTValueRequestEventRolloverSuppressedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a992f0

// @f4 0x140a99350
namespace f4m_140a99350 {
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent;  // BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray& array, BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99350

// @f4 0x140a993b0
namespace f4m_140a993b0 {
struct BSTEventSinkBlockPipboyOpeningEvent;  // BSTEventSink<BlockPipboyOpeningEvent>

// BSTArray<BSTEventSink<BlockPipboyOpeningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BlockPipboyOpeningEvent>*, BSTEventSink<BlockPipboyOpeningEvent>*>: tells whether two items are the same.
struct BSTEventSinkBlockPipboyOpeningEventEqualFunctor {
    bool operator()(const BSTEventSinkBlockPipboyOpeningEvent* a, const BSTEventSinkBlockPipboyOpeningEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBlockPipboyOpeningEventPtrArray& array, BSTEventSinkBlockPipboyOpeningEvent*& key, BSTEventSinkBlockPipboyOpeningEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBlockPipboyOpeningEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a993b0

// @f4 0x140a99410
namespace f4m_140a99410 {
struct BSTEventSinkBlockPipboyOpeningEvent;  // BSTEventSink<BlockPipboyOpeningEvent>

// BSTArray<BSTEventSink<BlockPipboyOpeningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBlockPipboyOpeningEventPtrArray& array, BSTEventSinkBlockPipboyOpeningEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBlockPipboyOpeningEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99410

// @f4 0x140a99470
namespace f4m_140a99470 {
struct BSTEventSinkIsPipboyActiveEvent;  // BSTEventSink<IsPipboyActiveEvent>

// BSTArray<BSTEventSink<IsPipboyActiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<IsPipboyActiveEvent>*, BSTEventSink<IsPipboyActiveEvent>*>: tells whether two items are the same.
struct BSTEventSinkIsPipboyActiveEventEqualFunctor {
    bool operator()(const BSTEventSinkIsPipboyActiveEvent* a, const BSTEventSinkIsPipboyActiveEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkIsPipboyActiveEventPtrArray& array, BSTEventSinkIsPipboyActiveEvent*& key, BSTEventSinkIsPipboyActiveEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkIsPipboyActiveEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99470

// @f4 0x140a994d0
namespace f4m_140a994d0 {
struct RegistryEntry;

struct RegistryEntries
{
    RegistryEntry** entries;
    uint32_t capacity;
    uint32_t storageFlags;
    uint32_t count;

    RegistryEntry* At(uint32_t index) const
    {
        return entries[index];
    }
};

bool FUN_140a994d0(const RegistryEntries* entries, RegistryEntry* const& key)
{
    const uint32_t count = entries->count;
    int32_t match = -1;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (match != -1)
            break;
        if (entries->At(index) == key)
            match = index;
    }
    return match != -1;
}
}   // namespace f4m_140a994d0

// @f4 0x140a99530
namespace f4m_140a99530 {
struct BSTEventSinkMenuModeChangeEvent;  // BSTEventSink<MenuModeChangeEvent>

// BSTArray<BSTEventSink<MenuModeChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MenuModeChangeEvent>*, BSTEventSink<MenuModeChangeEvent>*>: tells whether two items are the same.
struct BSTEventSinkMenuModeChangeEventEqualFunctor {
    bool operator()(const BSTEventSinkMenuModeChangeEvent* a, const BSTEventSinkMenuModeChangeEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMenuModeChangeEventPtrArray& array, BSTEventSinkMenuModeChangeEvent*& key, BSTEventSinkMenuModeChangeEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMenuModeChangeEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99530

// @f4 0x140a99590
namespace f4m_140a99590 {
struct BSTEventSinkMenuModeChangeEvent;  // BSTEventSink<MenuModeChangeEvent>

// BSTArray<BSTEventSink<MenuModeChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMenuModeChangeEventPtrArray& array, BSTEventSinkMenuModeChangeEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMenuModeChangeEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99590

// @f4 0x140a995f0
namespace f4m_140a995f0 {
struct BSTEventSinkQuickContainerStateRequiresUpdate;  // BSTEventSink<QuickContainerStateRequiresUpdate>

// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<QuickContainerStateRequiresUpdate>*, BSTEventSink<QuickContainerStateRequiresUpdate>*>: tells whether two items are the same.
struct BSTEventSinkQuickContainerStateRequiresUpdateEqualFunctor {
    bool operator()(const BSTEventSinkQuickContainerStateRequiresUpdate* a, const BSTEventSinkQuickContainerStateRequiresUpdate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkQuickContainerStateRequiresUpdatePtrArray& array, BSTEventSinkQuickContainerStateRequiresUpdate*& key, BSTEventSinkQuickContainerStateRequiresUpdateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkQuickContainerStateRequiresUpdate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a995f0

// @f4 0x140a99650
namespace f4m_140a99650 {
struct BSTEventSinkQuickContainerStateRequiresUpdate;  // BSTEventSink<QuickContainerStateRequiresUpdate>

// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkQuickContainerStateRequiresUpdatePtrArray& array, BSTEventSinkQuickContainerStateRequiresUpdate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkQuickContainerStateRequiresUpdate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99650

// @f4 0x140a996b0
namespace f4m_140a996b0 {
struct BSTEventSinkRolloverSuppressedEvent;  // BSTEventSink<RolloverSuppressedEvent>

// BSTArray<BSTEventSink<RolloverSuppressedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<RolloverSuppressedEvent>*, BSTEventSink<RolloverSuppressedEvent>*>: tells whether two items are the same.
struct BSTEventSinkRolloverSuppressedEventEqualFunctor {
    bool operator()(const BSTEventSinkRolloverSuppressedEvent* a, const BSTEventSinkRolloverSuppressedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkRolloverSuppressedEventPtrArray& array, BSTEventSinkRolloverSuppressedEvent*& key, BSTEventSinkRolloverSuppressedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkRolloverSuppressedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a996b0

// @f4 0x140a99710
namespace f4m_140a99710 {
struct BSTEventSinkRolloverSuppressedEvent;  // BSTEventSink<RolloverSuppressedEvent>

// BSTArray<BSTEventSink<RolloverSuppressedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkRolloverSuppressedEventPtrArray& array, BSTEventSinkRolloverSuppressedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkRolloverSuppressedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99710

// @f4 0x140a99770
namespace f4m_140a99770 {
struct Manager140a99770 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a99770 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a99770* DAT_145a65b30;
extern Source140a99770* DAT_1458cec18;
extern char DAT_145a65d80[];
Manager140a99770* FUN_140a9bad0(void* storage, void* source);
void FUN_140aa28e0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a99770(void* item)
{
    Manager140a99770* manager = DAT_145a65b30;
    if (manager == NULL)
    {
        manager = FUN_140a9bad0(DAT_145a65d80, DAT_1458cec18->data);
        DAT_145a65b30 = manager;
    }
    FUN_140aa28e0(manager->items, item);
}
}   // namespace f4m_140a99770

// @f4 0x140a997c0
namespace f4m_140a997c0 {
struct Manager140a997c0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a997c0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a997c0* DAT_145a5f750;
extern Source140a997c0* DAT_1458cec18;
extern char DAT_145a5f760[];
Manager140a997c0* FUN_1409e3310(void* storage, void* source);
void FUN_140aa2be0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a997c0(void* item)
{
    Manager140a997c0* manager = DAT_145a5f750;
    if (manager == NULL)
    {
        manager = FUN_1409e3310(DAT_145a5f760, DAT_1458cec18->data);
        DAT_145a5f750 = manager;
    }
    FUN_140aa2be0(manager->items, item);
}
}   // namespace f4m_140a997c0

// @f4 0x140a99810
namespace f4m_140a99810 {
struct Manager140a99810 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a99810 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a99810* DAT_145a65b40;
extern Source140a99810* DAT_1458cec18;
extern char DAT_145a65e60[];
Manager140a99810* FUN_140a9bc30(void* storage, void* source);
void FUN_140aa2ee0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a99810(void* item)
{
    Manager140a99810* manager = DAT_145a65b40;
    if (manager == NULL)
    {
        manager = FUN_140a9bc30(DAT_145a65e60, DAT_1458cec18->data);
        DAT_145a65b40 = manager;
    }
    FUN_140aa2ee0(manager->items, item);
}
}   // namespace f4m_140a99810

// @f4 0x140a99860
namespace f4m_140a99860 {
struct Manager140a99860 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a99860 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a99860* DAT_145a65868;
extern Source140a99860* DAT_1458cec18;
extern char DAT_145a658f0[];
Manager140a99860* FUN_140a8c4b0(void* storage, void* source);
void FUN_140aa31e0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a99860(void* item)
{
    Manager140a99860* manager = DAT_145a65868;
    if (manager == NULL)
    {
        manager = FUN_140a8c4b0(DAT_145a658f0, DAT_1458cec18->data);
        DAT_145a65868 = manager;
    }
    FUN_140aa31e0(manager->items, item);
}
}   // namespace f4m_140a99860

// @f4 0x140a998b0
namespace f4m_140a998b0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a65b10;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a65bc0;
Owner* FUN_140a9bd90(Pool* pool, Part* part);
void FUN_140aa34e0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140a998b0(Item* item)
{
    if (!DAT_145a65b10)
        DAT_145a65b10 = FUN_140a9bd90(&DAT_145a65bc0, &DAT_1458cec18->part);
    FUN_140aa34e0(&DAT_145a65b10->part, item);
}
}   // namespace f4m_140a998b0

// @f4 0x140a99900
namespace f4m_140a99900 {
struct Manager140a99900 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a99900 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a99900* DAT_145a65b38;
extern Source140a99900* DAT_1458cec18;
extern char DAT_145a65df0[];
Manager140a99900* FUN_140a9be40(void* storage, void* source);
void FUN_140aa37e0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a99900(void* item)
{
    Manager140a99900* manager = DAT_145a65b38;
    if (manager == NULL)
    {
        manager = FUN_140a9be40(DAT_145a65df0, DAT_1458cec18->data);
        DAT_145a65b38 = manager;
    }
    FUN_140aa37e0(manager->items, item);
}
}   // namespace f4m_140a99900

// @f4 0x140a99b80
namespace f4m_140a99b80 {
template <uint32_t N> class BSTSmallArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class T> struct ArrayQuickSortFunctor;

template <uint32_t N>
struct SmallArrayLayout_140a99b80
{
    uint32_t capacityAndFlags;
    union
    {
        void* heap;
        uint8_t local[N];
    } data;

    const void* GetData() const
    {
        return (capacityAndFlags & 0x80000000u) ? static_cast<const void*>(data.local) : data.heap;
    }
};

template <class T, class Allocator>
struct SortedArrayLayout_140a99b80 : SmallArrayLayout_140a99b80<8>, BSTArrayBase
{
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(SmallArrayLayout_140a99b80<8>::GetData())[index];
    }

    uint32_t GetSize() const
    {
        return size;
    }
};

template <class T, class Allocator>
inline bool FindInsertIndex_140a99b80(
    const SortedArrayLayout_140a99b80<T, Allocator>& arArray,
    const T& arValue,
    uint32_t& auiIndex)
{
    auiIndex = 0xFFFFFFFFu;
    bool bFound = false;

    if (arArray.GetSize() == 0)
    {
        auiIndex = 0;
    }
    else
    {
        int32_t iLow = 0;
        int32_t iHigh = static_cast<int32_t>(arArray.GetSize()) - 1;
        while (iLow <= iHigh && auiIndex == 0xFFFFFFFFu)
        {
            int32_t iMid = iLow + ((iHigh - iLow) >> 1);
            const T& rMid = arArray[static_cast<uint32_t>(iMid)];
            if (arValue <= rMid)
            {
                if (rMid > arValue)
                {
                    iHigh = iMid - 1;
                }
                else
                {
                    auiIndex = static_cast<uint32_t>(iMid);
                    bFound = true;
                }
            }
            else
            {
                iLow = iMid + 1;
            }
        }
        if (auiIndex == 0xFFFFFFFFu)
        {
            auiIndex = static_cast<uint32_t>(iLow);
        }
    }

    return bFound;
}

template <class T, class Functor, class Allocator, class Value>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor);

// src: PC_PDB_2019 0x140a99b80
template <>
unsigned int SortedFind<unsigned short, ArrayQuickSortFunctor<unsigned short>, BSTSmallArrayHeapAllocator<8>, unsigned short>(
    const BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >& arArray,
    const unsigned short& arValue,
    const ArrayQuickSortFunctor<unsigned short>& arFunctor)
{
    uint32_t uiResult = 0xFFFFFFFFu;
    const SortedArrayLayout_140a99b80<unsigned short, BSTSmallArrayHeapAllocator<8> >& view =
        *static_cast<const SortedArrayLayout_140a99b80<unsigned short, BSTSmallArrayHeapAllocator<8> >*>(static_cast<const void*>(&arArray));
    return FindInsertIndex_140a99b80(view, arValue, uiResult) ? uiResult : 0xFFFFFFFFu;
}

}   // namespace f4m_140a99b80

// @f4 0x140a99c30
namespace f4m_140a99c30 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    const void* GetData() const
    {
        return (m_uiCapacityAndFlags & 0x80000000u) ? static_cast<const void*>(m_kData.aLocal) : m_kData.pHeap;
    }

    uint32_t m_uiCapacityAndFlags;
    union
    {
        void* pHeap;
        uint8_t aLocal[N];
    } m_kData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const
    {
        return static_cast<const T*>(Allocator::GetData())[auiIndex];
    }

    uint32_t GetSize() const
    {
        return size;
    }
};

template <class T, class Allocator>
inline bool FindInsertIndex(
    const BSTArray<T, Allocator>& arArray,
    const T& arValue,
    uint32_t& auiIndex)
{
    auiIndex = 0xFFFFFFFFu;
    bool bFound = false;

    if (arArray.GetSize() == 0)
    {
        auiIndex = 0;
    }
    else
    {
        int32_t iLow = 0;
        int32_t iHigh = static_cast<int32_t>(arArray.GetSize()) - 1;
        while (iLow <= iHigh && auiIndex == 0xFFFFFFFFu)
        {
            int32_t iMid = iLow + ((iHigh - iLow) >> 1);
            const T& rMid = arArray[static_cast<uint32_t>(iMid)];
            if (arValue <= rMid)
            {
                if (rMid > arValue)
                {
                    iHigh = iMid - 1;
                }
                else
                {
                    auiIndex = static_cast<uint32_t>(iMid);
                    bFound = true;
                }
            }
            else
            {
                iLow = iMid + 1;
            }
        }
        if (auiIndex == 0xFFFFFFFFu)
        {
            auiIndex = static_cast<uint32_t>(iLow);
        }
    }

    return bFound;
}

template <class T, class Allocator>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const T& arValue);

// src: PC_PDB_2019 0x140a99c30
template <>
unsigned int SortedFind<unsigned short, BSTSmallArrayHeapAllocator<8> >(
    const BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >& arArray,
    const unsigned short& arValue)
{
    uint32_t uiResult = 0xFFFFFFFFu;
    return FindInsertIndex(arArray, arValue, uiResult) ? uiResult : 0xFFFFFFFFu;
}
}   // namespace f4m_140a99c30

// @f4 0x140a99ce0
namespace f4m_140a99ce0 {
class SortedArray;

extern int32_t FUN_140a97ef0(const SortedArray* entries, const uint16_t& entry);
extern void FUN_140aa1f00(SortedArray* entries, uint32_t index, const uint16_t& entry);

int32_t FUN_140a99ce0(SortedArray* entries, const uint16_t& entry)
{
    const int32_t index = FUN_140a97ef0(entries, entry);
    if (index != -1)
        FUN_140aa1f00(entries, index, entry);
    return index;
}
}   // namespace f4m_140a99ce0

// @f4 0x140a99d20
namespace f4m_140a99d20 {
template<unsigned N>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[N];
    } storage;
    void* GetData() {
        if (capacity & 0x80000000u)
            return storage.local;
        return storage.heap;
    }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->GetData())[i]; }
    void FUN_140aa1f00(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x140a99d20
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.FUN_140aa1f00(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >&, const unsigned short&);
}   // namespace f4m_140a99d20

// @f4 0x140a99dc0
namespace f4m_140a99dc0 {
class SortedArray;
struct ArrayEntry;
class EntryOrder;

extern int32_t FUN_140a98030(const SortedArray* entries, const ArrayEntry& entry, const EntryOrder& compare);
extern void FUN_140aa1fa0(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t FUN_140a99dc0(SortedArray* entries, const ArrayEntry& entry, const EntryOrder& compare)
{
    const int32_t index = FUN_140a98030(entries, entry, compare);
    if (index != -1)
        FUN_140aa1fa0(entries, index, entry);
    return index;
}
}   // namespace f4m_140a99dc0

// @f4 0x140a99ee0
namespace f4m_140a99ee0 {
struct Object;

struct Object
{
	char pad00[0x78];
	unsigned char u78;
};

unsigned __int64 FUN_140aed4c0();
unsigned __int64 FUN_140a96890(Object*, unsigned __int64, unsigned __int64);

void FUN_140a99ee0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = FUN_140aed4c0();
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = FUN_140a96890(apThis, auiArg1, auiArg2);
	unsigned __int64 v1 = r1;
	apThis->u78 = 0;
}
}   // namespace f4m_140a99ee0

// @f4 0x140a99fa0
namespace f4m_140a99fa0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140a99fa0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140a99fa0* FUN_140a99fa0();
};

extern void FUN_141b10d00(void*);

Cls140a99fa0* Cls140a99fa0::FUN_140a99fa0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140a99fa0

// @f4 0x140a99fd0
namespace f4m_140a99fd0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140a99fd0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140a99fd0* FUN_140a99fd0();
};

extern void FUN_141b10d00(void*);

Cls140a99fd0* Cls140a99fd0::FUN_140a99fd0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140a99fd0

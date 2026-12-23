// src/f4staging/f4blk_140430000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>
#include "BSSpinLock.h"

// @f4 0x1404330c0
namespace f4m_1404330c0 {
uint64_t FUN_141b41e60(uint64_t);

uint64_t FUN_1404330c0(uint64_t arg1)
{
    FUN_141b41e60((arg1 + 0x18));
    FUN_141b41e60(arg1 + 0x10);
    return FUN_141b41e60(arg1 + 0x8);
}
}   // namespace f4m_1404330c0

// @f4 0x1404331b0
namespace f4m_1404331b0 {
struct Info_1404331b0
{
    void* type;                 // 0x00
};

extern void* DAT_145b02e50;

Info_1404331b0* FUN_1416269a0(void* object);
int FUN_140432170(void* context, void* object, Info_1404331b0* info);

// Visitor step: objects whose info has type DAT_145b02e50 are handled by FUN_140432170; the walk continues otherwise.
int FUN_1404331b0(void** context, void** object)
{
    int result = 1;
    if (*object) {
        Info_1404331b0* info = FUN_1416269a0(*object);
        if (info->type == DAT_145b02e50)
            result = FUN_140432170(*context, *object, info);
    }
    return result;
}
}   // namespace f4m_1404331b0

// @f4 0x140433210
namespace f4m_140433210 {
uint64_t FUN_14081d260(uint64_t, uint64_t);
class DispatchInterface140433210_51 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface140433210_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint8_t FUN_140433210(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg3 + 0x40);
    outputValue1 = 0;
    if (!(value91 == 0)) {
        const uint64_t value271 = *reinterpret_cast<const uint64_t*>(value91);
        reinterpret_cast<DispatchInterface140433210_23*>(value91)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    }
    const uint64_t value381 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult461 = FUN_14081d260(value381, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value511 = outputValue1;
    if (!(value511 == 0)) {
        const uint32_t atomicValue641 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value511 + 0x8)->fetch_add((static_cast<uint32_t>(callResult461) | 0xffffffffu)));
        if (!((atomicValue641 - 1) != 0)) {
            const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value511);
            reinterpret_cast<DispatchInterface140433210_51*>(value511)->Invoke(1);
        }
    }
    return 1;
}
}   // namespace f4m_140433210

// @f4 0x140433270
namespace f4m_140433270 {
uint64_t FUN_14081d0a0(uint64_t, uint64_t, uint8_t);
class DispatchInterface140433270_54 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface140433270_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint8_t FUN_140433270(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg3 + 0x40);
    outputValue1 = 0;
    if (!(value91 == 0)) {
        const uint64_t value271 = *reinterpret_cast<const uint64_t*>(value91);
        reinterpret_cast<DispatchInterface140433270_23*>(value91)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    }
    const uint64_t value381 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult491 = FUN_14081d0a0(value381, reinterpret_cast<uintptr_t>(&outputValue1), 1);
    const uint64_t value541 = outputValue1;
    if (!(value541 == 0)) {
        const uint32_t atomicValue671 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value541 + 0x8)->fetch_add((static_cast<uint32_t>(callResult491) | 0xffffffffu)));
        if (!((atomicValue671 - 1) != 0)) {
            const uint64_t value761 = *reinterpret_cast<const uint64_t*>(value541);
            reinterpret_cast<DispatchInterface140433270_54*>(value541)->Invoke(1);
        }
    }
    return 1;
}
}   // namespace f4m_140433270

// @f4 0x1404332d0
namespace f4m_1404332d0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140f8f910(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1404332d0(void* object, uint32_t flags)
{
    FUN_140f8f910(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404332d0

// @f4 0x140433330
namespace f4m_140433330 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140f8fc90(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140433330(void* object, uint32_t flags)
{
    FUN_140f8fc90(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140433330

// @f4 0x140433390
namespace f4m_140433390 {
struct BShkbVisitor;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1416a5670(BShkbVisitor* visitor);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

BShkbVisitor* FUN_140433390(BShkbVisitor* visitor, uint32_t deletionFlags)
{
    FUN_1416a5670(visitor);
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, visitor, false);
    }
    return visitor;
}
}   // namespace f4m_140433390

// @f4 0x1404333f0
namespace f4m_1404333f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c896e8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1404333f0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c896e8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1404333f0

// @f4 0x140433440
namespace f4m_140433440 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c89778;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140433440(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c89778;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140433440

// @f4 0x140433490
namespace f4m_140433490 {
struct BShkbVisitor;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1416a5670(BShkbVisitor* visitor);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

BShkbVisitor* FUN_140433490(BShkbVisitor* visitor, uint32_t deletionFlags)
{
    FUN_1416a5670(visitor);
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, visitor, false);
    }
    return visitor;
}
}   // namespace f4m_140433490

// @f4 0x1404334f0
namespace f4m_1404334f0 {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404334f0(BSTEventSinkBSActiveGraphIfInactiveEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSActiveGraphIfInactiveEventPtrArray::FUN_1404334f0(BSTEventSinkBSActiveGraphIfInactiveEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSActiveGraphIfInactiveEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSActiveGraphIfInactiveEvent**>(data)[index]) BSTEventSinkBSActiveGraphIfInactiveEvent*(item);
    }
    return index;
}
}   // namespace f4m_1404334f0

// @f4 0x140433550
namespace f4m_140433550 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;
extern const char DAT_142c4bb83;

extern uint32_t FUN_141b10d80(void* pBase, void* pFunctor, uint32_t uiAlloc, uint32_t uiElemSize);
extern void FUN_14003b0a0(void* pDst, const char* pStr, uint32_t uArg3);

struct BSTArrayAllocatorFunctor_140433550 {
    void* vftable;
    void* m_pArray;
};

struct Elem_140433550 {
    uint8_t m_o0[0x108];
    const char* m_o108;
    uint32_t m_o110;
    uint8_t m_o114[0x4];
};

struct Array_140433550 {
    uint8_t m_o0[0x8];
    void* m_o8;
    uint32_t m_o10;
    uint8_t m_o14[0x4];
    uint8_t m_o18[0x8];
};

uint32_t FUN_140433550(Array_140433550* pThis, const Elem_140433550* pSrc) {
    BSTArrayAllocatorFunctor_140433550 functor;
    functor.vftable = &DAT_142c49db8;
    functor.m_pArray = pThis;

    uint32_t idx = FUN_141b10d80(&pThis->m_o18, &functor, pThis->m_o10, 0x118);
    functor.vftable = &DAT_142c496c8;

    if (idx != 0xFFFFFFFFu) {
        Elem_140433550* pElem = reinterpret_cast<Elem_140433550*>(
            reinterpret_cast<uint8_t*>(pThis->m_o8) + static_cast<size_t>(idx) * 0x118);
        if (pElem != nullptr) {
            pElem->m_o108 = nullptr;
            pElem->m_o110 = 0;
            const char* pStr = pSrc->m_o108 != nullptr ? pSrc->m_o108 : &DAT_142c4bb83;
            FUN_14003b0a0(pElem, pStr, 0);
        }
    }

    return idx;
}
}   // namespace f4m_140433550

// @f4 0x1404335f0
namespace f4m_1404335f0 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_1404335f0(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_1404335f0

// @f4 0x140433660
namespace f4m_140433660 {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSActiveGraphIfInactiveEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSActiveGraphIfInactiveEvent*));
}
}   // namespace f4m_140433660

// @f4 0x140433740
namespace f4m_140433740 {
struct Listener;
struct ListenerArray
{
    Listener** entries;
    uint32_t capacity;
    uint32_t count;
    uint32_t size;

    uint32_t Find(Listener* listener) const
    {
        uint32_t found = uint32_t(-1);
        for (uint32_t index = 0; index < size && found == uint32_t(-1); ++index)
            if (entries[index] == listener)
                found = index;
        return found;
    }
};

struct AllocatorFunctor
{
    const void* virtualTable;
    ListenerArray* array;
};

struct EventLock
{
    uint32_t ownerThread;
    volatile long depth;

    void Release(uint32_t noOwner)
    {
        const long previous = depth;
        const long remaining = previous - 1;
        if (remaining == 0)
        {
            ownerThread = noOwner;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, noOwner, previous);
        }
        else
            _InterlockedDecrement(&depth);
    }
};

struct EventSource
{
    EventLock lock;
    ListenerArray listeners;
    ListenerArray pendingAdditions;
    ListenerArray pendingRemovals;
    uint8_t dispatching;
};

extern const void* DAT_142c4a948[];

void FUN_1400244d0(EventLock* lock, uint32_t delay);
void FUN_141b10d10(uint32_t* size, Listener** entries, uint32_t index, uint32_t moveFrom,
                   uint32_t moveCount, uint32_t stride);
uint32_t FUN_141b10d80(uint32_t* size, AllocatorFunctor* allocator, uint32_t capacity, uint32_t stride);

__forceinline void AddListener(ListenerArray& listeners, Listener* listener)
{
    if (listeners.Find(listener) == uint32_t(-1))
    {
        AllocatorFunctor allocator;
        allocator.array = &listeners;
        allocator.virtualTable = DAT_142c4a948;
        const uint32_t index = FUN_141b10d80(&listeners.size, &allocator, listeners.capacity, sizeof(Listener*));
        if (index != uint32_t(-1))
        {
            Listener** slot = &listeners.entries[index];
            if (slot)
                *slot = listener;
        }
    }
}

void FUN_140433740(EventSource* source, Listener* listener)
{
    if (listener)
    {
        FUN_1400244d0(&source->lock, 0);
        const uint32_t noOwner = 0;
        if (source->dispatching > noOwner)
            AddListener(source->pendingAdditions, listener);
        else
            AddListener(source->listeners, listener);

        ListenerArray& removals = source->pendingRemovals;
        uint32_t index = uint32_t(-1);
        uint32_t candidate = 0;
        if (removals.size != 0)
        {
            size_t offset = 0;
            do
            {
                if (index != uint32_t(-1))
                    break;
                const char* storage = reinterpret_cast<const char*>(removals.entries);
                if (*reinterpret_cast<Listener* const*>(storage + offset) == listener)
                    index = candidate;
                ++candidate;
                offset += sizeof(Listener*);
            } while (candidate < removals.size);
        }
        if (index != uint32_t(-1))
        {
            const uint32_t following = removals.size - index - 1;
            const uint32_t moveCount = following < 1 ? following : 1;
            FUN_141b10d10(&removals.size, removals.entries, index, removals.size - moveCount, moveCount, sizeof(Listener*));
            --removals.size;
        }
        source->lock.Release(noOwner);
    }
}
}   // namespace f4m_140433740

// @f4 0x1404338f0
namespace f4m_1404338f0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_1404338f0(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_1404338f0

// @f4 0x140433af0
namespace f4m_140433af0 {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140433af0(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBSActiveGraphIfInactiveEventPtrArray::FUN_140433af0(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkBSActiveGraphIfInactiveEvent*));
    size -= count;
}
}   // namespace f4m_140433af0

// @f4 0x140433b90
namespace f4m_140433b90 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140433af0(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_140433b90(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_140433af0(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140433b90

// @f4 0x140433d30
namespace f4m_140433d30 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_14042e1b0(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_140433d30(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_14042e1b0(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140433d30

// @f4 0x140433ed0
namespace f4m_140433ed0 {
// src: PC_PDB_2019 0x140433ed0

class hkbNode
{
public:
    unsigned char unk00[0x42];
    unsigned char m_cloneState;
    unsigned char m_type;
    unsigned char unk44[0x7A];
    unsigned char m_byteBE;
    unsigned char unkBF;
};

class InactiveGraphCheckVisitor
{
public:
    void* mVtable;
    unsigned char unk08[0x10];
    bool m_bInactive;
};

namespace BSAnimGraphVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kSkip = 1
    };
}

BSAnimGraphVisit::BSVisitControl FUN_140433ed0(InactiveGraphCheckVisitor* self, hkbNode* apNode)
{
    if (apNode)
    {
        unsigned char ucType = apNode->m_type;
        if ((unsigned char)(ucType - 0x30) <= 0xf)
        {
            self->m_bInactive = false;
        }
        else
        {
            int iType = ucType;
            switch (iType)
            {
            case 0xf:
                self->m_bInactive = false;
                break;
            case 4:
                self->m_bInactive = apNode->m_byteBE == 2;
                break;
            }
        }
    }
    return self->m_bInactive ? BSAnimGraphVisit::kContinue : BSAnimGraphVisit::kSkip;
}
}   // namespace f4m_140433ed0

// @f4 0x140433f20
namespace f4m_140433f20 {
struct SourceStruct
{
    uint8_t unk00[24];
};

extern "C" uint64_t* FUN_140433f20(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}
}   // namespace f4m_140433f20

// @f4 0x140433f40
namespace f4m_140433f40 {
// FUN_140433f40: end() of an array of 0x118-byte entries (null when empty).

struct Entry118
{
    unsigned char data[0x118];
};

struct Entry118Iterator
{
    Entry118* ptr;
};

struct Entry118Array
{
    Entry118Iterator FUN_140433f40() const;

    void* unk00;
    Entry118* data;
    unsigned char pad10[0x8];
    unsigned int size;
};

Entry118Iterator Entry118Array::FUN_140433f40() const
{
    Entry118Iterator it;
    unsigned int count = size;
    if (!count) {
        it.ptr = 0;
        return it;
    }
    it.ptr = data + count;
    return it;
}
}   // namespace f4m_140433f40

// @f4 0x140433f70
namespace f4m_140433f70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t unk40;
    uint8_t unk42;
    uint8_t unk43;
};

unsigned int FUN_140433f70(UnkObject* self) {
    return self->unk43;
}
}   // namespace f4m_140433f70

// @f4 0x140433f80
namespace f4m_140433f80 {
// Reasoned: whether the type byte at 0x43 is in 0x30..0x3F.
struct FUN_140433f80_Object
{
    bool FUN_140433f80() const;

    uint8_t unk00[0x43];
    uint8_t type; // 0x43
};

bool FUN_140433f80_Object::FUN_140433f80() const
{
    return type >= 0x30 && type <= 0x3F;
}
}   // namespace f4m_140433f80

// @f4 0x140433f90
namespace f4m_140433f90 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140433f90(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140433f90

// @f4 0x140433fb0
namespace f4m_140433fb0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140433fb0(void **item);
};

bool HolderStub::FUN_140433fb0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140433fb0

// @f4 0x140433ff0
namespace f4m_140433ff0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140433ff0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140433ff0

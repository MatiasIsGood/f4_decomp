// src/f4staging/f4blk_140a60000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a6f040
namespace f4m_140a6f040 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a6f040(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a6f040

// @f4 0x140a6f0a0
namespace f4m_140a6f0a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a6f0a0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a6f0a0

// @f4 0x140a6f100
namespace f4m_140a6f100 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a6f100(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a6f100

// @f4 0x140a6f160
namespace f4m_140a6f160 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a6f160(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a6f160

// @f4 0x140a6f1c0
namespace f4m_140a6f1c0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a6f1c0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a6f1c0

// @f4 0x140a6f220
namespace f4m_140a6f220 {
struct ArrayEntry;

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ArrayEntry** Slot(uint32_t index) const
    {
        return static_cast<ArrayEntry**>(allocator.data) + index;
    }
};

template <class Item>
inline void CopyConstructEntry(Item* destination, const Item& source)
{
    new (destination) Item(source);
}

uint32_t FUN_140a6f220(EntryArray* array, ArrayEntry* const& value)
{
    const uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->allocator);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(value));
    if (index != UINT32_MAX)
        CopyConstructEntry(array->Slot(index), value);
    return index;
}
}   // namespace f4m_140a6f220

// @f4 0x140a6f280
namespace f4m_140a6f280 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a6f280(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a6f280

// @f4 0x140a6f2e0
namespace f4m_140a6f2e0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a6f2e0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a6f2e0

// @f4 0x140a6f340
namespace f4m_140a6f340 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a6f340(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a6f340

// @f4 0x140a6f3a0
namespace f4m_140a6f3a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a6f3a0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a6f3a0

// @f4 0x140a6f400
namespace f4m_140a6f400 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a6f400(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a6f400

// @f4 0x140a6f460
namespace f4m_140a6f460 {
struct BSTEventSinkHUDNotificationEvent;  // BSTEventSink<HUDNotificationEvent>

// BSTArray<BSTEventSink<HUDNotificationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDNotificationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDNotificationEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDNotificationEvent*));
}
}   // namespace f4m_140a6f460

// @f4 0x140a6f4a0
namespace f4m_140a6f4a0 {
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjective;  // BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjectivePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjective*));
}
}   // namespace f4m_140a6f4a0

// @f4 0x140a6f4e0
namespace f4m_140a6f4e0 {
struct BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEvent*));
}
}   // namespace f4m_140a6f4e0

// @f4 0x140a6f520
namespace f4m_140a6f520 {
struct BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEvent*));
}
}   // namespace f4m_140a6f520

// @f4 0x140a6f560
namespace f4m_140a6f560 {
struct BSTEventSinkBSTValueRequestEventHUDTutorialTextEvent;  // BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDTutorialTextEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDTutorialTextEvent*));
}
}   // namespace f4m_140a6f560

// @f4 0x140a6f5a0
namespace f4m_140a6f5a0 {
struct BSTEventSinkBSTValueRequestEventShowingExperienceEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventShowingExperienceEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventShowingExperienceEvent*));
}
}   // namespace f4m_140a6f5a0

// @f4 0x140a6f5e0
namespace f4m_140a6f5e0 {
struct BSTEventSinkCanDisplayNextHUDObjective;  // BSTEventSink<CanDisplayNextHUDObjective>

// BSTArray<BSTEventSink<CanDisplayNextHUDObjective>*, BSTArrayHeapAllocator>
struct BSTEventSinkCanDisplayNextHUDObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCanDisplayNextHUDObjectivePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCanDisplayNextHUDObjective*));
}
}   // namespace f4m_140a6f5e0

// @f4 0x140a6f620
namespace f4m_140a6f620 {
struct BSTEventSinkHUDExperienceUpdateEvent;  // BSTEventSink<HUDExperienceUpdateEvent>

// BSTArray<BSTEventSink<HUDExperienceUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDExperienceUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDExperienceUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDExperienceUpdateEvent*));
}
}   // namespace f4m_140a6f620

// @f4 0x140a6f660
namespace f4m_140a6f660 {
struct BSTEventSinkHUDNotificationDisplayEvent;  // BSTEventSink<HUDNotificationDisplayEvent>

// BSTArray<BSTEventSink<HUDNotificationDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDNotificationDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDNotificationDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDNotificationDisplayEvent*));
}
}   // namespace f4m_140a6f660

// @f4 0x140a6f6a0
namespace f4m_140a6f6a0 {
struct BSTEventSinkHUDObjectiveDisplayEvent;  // BSTEventSink<HUDObjectiveDisplayEvent>

// BSTArray<BSTEventSink<HUDObjectiveDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDObjectiveDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDObjectiveDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDObjectiveDisplayEvent*));
}
}   // namespace f4m_140a6f6a0

// @f4 0x140a6f6e0
namespace f4m_140a6f6e0 {
struct BSTEventSinkHUDTutorialTextEvent;  // BSTEventSink<HUDTutorialTextEvent>

// BSTArray<BSTEventSink<HUDTutorialTextEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDTutorialTextEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDTutorialTextEvent*));
}
}   // namespace f4m_140a6f6e0

// @f4 0x140a6f720
namespace f4m_140a6f720 {
struct BSTEventSinkShowingExperienceEvent;  // BSTEventSink<ShowingExperienceEvent>

// BSTArray<BSTEventSink<ShowingExperienceEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkShowingExperienceEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkShowingExperienceEvent*));
}
}   // namespace f4m_140a6f720

// @f4 0x140a6f760
namespace f4m_140a6f760 {
// A BSTArray of 0x70-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray70 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x70-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a6f760(HeapArray70* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x70);
}
}   // namespace f4m_140a6f760

// @f4 0x140a6f7a0
namespace f4m_140a6f7a0 {
// A BSTArray of 0x10-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray10 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a6f7a0(HeapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_140a6f7a0

// @f4 0x140a6f8c0
namespace f4m_140a6f8c0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Opt_a6f8c0 {
    uint64_t s1;
    uint64_t s2;
    uint8_t has;
    uint8_t unk11[7];
};

struct Mgr_a6f8c0 {
    uint8_t unk00[0x10];
    uint8_t sub10[8];
};

struct Obj_a6f8c0 {
    uint8_t unk00[8];
    uint64_t s1;
    uint64_t s2;
    uint8_t has;
    uint8_t unk19[7];
    BSSpinLock lock;
};

extern Mgr_a6f8c0* DAT_145a64c38;
extern uint8_t DAT_145a650b0;
extern uint8_t* DAT_1458cec18;

extern "C" void __fastcall FUN_141b42770(uint64_t* dst, uint64_t* src);
extern "C" void __fastcall FUN_141b427e0(uint64_t* s);
extern "C" Mgr_a6f8c0* __fastcall FUN_140a6bc70(void* p1, void* p2);
extern "C" void __fastcall FUN_140a718f0(void* sub, Opt_a6f8c0* opt);

void __fastcall target_140a6f8c0(Obj_a6f8c0* self) {
    LockGuard guard(&self->lock);
    if (self->has) {
        Opt_a6f8c0 opt;
        opt.has = 0;
        FUN_141b42770(&opt.s1, &self->s1);
        FUN_141b42770(&opt.s2, &self->s2);
        opt.has = 1;
        Mgr_a6f8c0* mgr = DAT_145a64c38;
        if (!mgr) {
            mgr = FUN_140a6bc70(&DAT_145a650b0, DAT_1458cec18 + 0x10);
            DAT_145a64c38 = mgr;
        }
        FUN_140a718f0(mgr->sub10, &opt);
        if (opt.has) {
            FUN_141b427e0(&opt.s2);
            FUN_141b427e0(&opt.s1);
        }
    } else {
        Opt_a6f8c0 opt2;
        opt2.has = 0;
        Mgr_a6f8c0* mgr = DAT_145a64c38;
        if (!mgr) {
            mgr = FUN_140a6bc70(&DAT_145a650b0, DAT_1458cec18 + 0x10);
            DAT_145a64c38 = mgr;
        }
        FUN_140a718f0(mgr->sub10, &opt2);
        if (opt2.has) {
            FUN_141b427e0(&opt2.s2);
            FUN_141b427e0(&opt2.s1);
        }
    }
}
}   // namespace f4m_140a6f8c0

// @f4 0x140a6f9f0
namespace f4m_140a6f9f0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Opt_a6f9f0 {
    uint64_t str;
    uint8_t b0;
    uint8_t b1;
    uint8_t unk0a[6];
    uint8_t has;
    uint8_t unk11[7];
};

struct Mgr_a6f9f0 {
    uint8_t unk00[0x10];
    uint8_t sub10[8];
};

struct Obj_a6f9f0 {
    uint8_t unk00[8];
    uint64_t str;
    uint8_t b0;
    uint8_t b1;
    uint8_t unk12[6];
    uint8_t has;
    uint8_t unk19[7];
    BSSpinLock lock;
};

extern Mgr_a6f9f0* DAT_145a64c30;
extern uint8_t DAT_145a65040;
extern uint8_t* DAT_1458cec18;

extern "C" void __fastcall FUN_141b42770(uint64_t* dst, uint64_t* src);
extern "C" void __fastcall FUN_141b427e0(uint64_t* s);
extern "C" Mgr_a6f9f0* __fastcall FUN_140a6bd20(void* p1, void* p2);
extern "C" void __fastcall FUN_140a71bf0(void* sub, Opt_a6f9f0* opt);

void __fastcall target_140a6f9f0(Obj_a6f9f0* self) {
    LockGuard guard(&self->lock);
    if (self->has) {
        Opt_a6f9f0 opt;
        opt.has = 0;
        FUN_141b42770(&opt.str, &self->str);
        opt.has = 1;
        opt.b0 = self->b0;
        opt.b1 = self->b1;
        Mgr_a6f9f0* mgr = DAT_145a64c30;
        if (!mgr) {
            mgr = FUN_140a6bd20(&DAT_145a65040, DAT_1458cec18 + 0x10);
            DAT_145a64c30 = mgr;
        }
        FUN_140a71bf0(mgr->sub10, &opt);
        if (opt.has) {
            FUN_141b427e0(&opt.str);
        }
    } else {
        Opt_a6f9f0 opt2;
        opt2.has = 0;
        Mgr_a6f9f0* mgr = DAT_145a64c30;
        if (!mgr) {
            mgr = FUN_140a6bd20(&DAT_145a65040, DAT_1458cec18 + 0x10);
            DAT_145a64c30 = mgr;
        }
        FUN_140a71bf0(mgr->sub10, &opt2);
        if (opt2.has) {
            FUN_141b427e0(&opt2.str);
        }
    }
}
}   // namespace f4m_140a6f9f0

// @f4 0x140a6fb00
namespace f4m_140a6fb00 {
// Two-word key taken from the owner and handed to a work entry.
struct Key {
    uint32_t unk00;
    uint32_t unk04;
};

// Work entry: a payload pointer and a flag telling whether it was filled in.
struct Entry {
    Entry() : valid(false) {}

    void* payload;
    bool valid;
};

// Inner object of the manager that queues entries.
struct Sink {
    uint32_t unk00;
};

// Queues work entries; the sink sits at +0x10.
struct Manager {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    Sink sink;
};

// The object this function runs on.
struct Owner {
    uint32_t unk00;
    uint32_t unk04;
    Key key;
    bool enabled;
    uint8_t unk11;
    uint16_t unk12;
    uint32_t unk14;
    BSSpinLock lock;
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t mode);
void FUN_141b41d70(Entry* entry, Key* key);
Manager* FUN_140a41530(void* type, void* context);
void FUN_140a71ef0(Sink* sink, Entry* entry);
void FUN_141b41e60(Entry* entry);

extern char DAT_145a61d10;
extern uint8_t* DAT_1458cec18;
extern Manager* DAT_145a61b80;

// Queues one work entry built from the owner's key, then releases the lock.
void FUN_140a6fb00(Owner* self)
{
    BSSpinLock* held = &self->lock;
    FUN_1400244d0(held, 0);

    if (self->enabled) {
        Entry entry;
        FUN_141b41d70(&entry, &self->key);
        entry.valid = true;
        Manager* manager = DAT_145a61b80;
        if (manager == 0) {
            manager = FUN_140a41530(&DAT_145a61d10, DAT_1458cec18 + 0x10);
            DAT_145a61b80 = manager;
        }
        FUN_140a71ef0(&manager->sink, &entry);
        if (entry.valid)
            FUN_141b41e60(&entry);
    } else {
        Entry entry;
        Manager* manager = DAT_145a61b80;
        if (manager == 0) {
            manager = FUN_140a41530(&DAT_145a61d10, DAT_1458cec18 + 0x10);
            DAT_145a61b80 = manager;
        }
        FUN_140a71ef0(&manager->sink, &entry);
        if (entry.valid)
            FUN_141b41e60(&entry);
    }

    if (held != 0) {
        uint32_t previous = held->lockCount;
        uint32_t remaining = previous - 1;
        if (remaining == 0) {
            held->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&held->lockCount, remaining, previous);
        } else {
            _InterlockedDecrement((long*)&held->lockCount);
        }
    }
}
}   // namespace f4m_140a6fb00

// @f4 0x140a6fc00
namespace f4m_140a6fc00 {
// The unit already defines Blocker, Entry and Key for an earlier match in this file, so they stay
// incomplete here; this function only forwards pointers to them and converts at the call boundary.
struct Blocker;
struct Entry;
struct Key;

// Key read out of the publisher: two words.
struct RequestKey
{
    uint32_t unk00;
    uint32_t unk04;
};

// Work request built on the stack and handed to the manager.
struct Request
{
    Request() : valid(false) {}

    void* unk00;   // 00
    bool valid;    // 08
};

// Inner object of the manager that receives the requests.
struct TaskSink
{
    uint32_t unk00;
};

struct TaskManager
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    TaskSink sink;    // 10
};

// Word plus reference count kept at 0x18 of the publisher.
struct RefBlock
{
    uint32_t unk00;       // 00
    volatile long count;  // 04
};

// The object the entry point works on.
struct Publisher
{
    uint32_t unk00;
    uint32_t unk04;
    RequestKey key;    // 08
    bool enabled;      // 10
    uint8_t unk11;
    uint16_t unk12;
    uint32_t unk14;
    RefBlock blocker;  // 18
};

void FUN_1400244d0(Blocker* blocker, int mode);
void FUN_141b41d70(Entry* entry, Key* key);
void FUN_141b41e60(Entry* entry);
TaskManager* FUN_140a6bdd0(void* type, void* context);
void FUN_140a721f0(void* target, Request* request);

extern char DAT_145a64fd0;
extern uint8_t* DAT_1458cec18;
extern TaskManager* DAT_145a64c28;

// Publishes a work request to the second manager, then drops the publisher's block reference.
void FUN_140a6fc00(Publisher* self)
{
    RefBlock* blocker = &self->blocker;
    FUN_1400244d0((Blocker*)blocker, 0);

    if (self->enabled) {
        Request request;
        FUN_141b41d70((Entry*)&request, (Key*)&self->key);
        request.valid = true;
        TaskManager* manager = DAT_145a64c28;
        if (manager == 0) {
            manager = FUN_140a6bdd0(&DAT_145a64fd0, DAT_1458cec18 + 0x10);
            DAT_145a64c28 = manager;
        }
        FUN_140a721f0(&manager->sink, &request);
        if (request.valid)
            FUN_141b41e60((Entry*)&request);
    } else {
        Request request;
        TaskManager* manager = DAT_145a64c28;
        if (manager == 0) {
            manager = FUN_140a6bdd0(&DAT_145a64fd0, DAT_1458cec18 + 0x10);
            DAT_145a64c28 = manager;
        }
        FUN_140a721f0(&manager->sink, &request);
        if (request.valid)
            FUN_141b41e60((Entry*)&request);
    }

    if (blocker != 0) {
        long expected = blocker->count;
        long next = expected - 1;
        if (next == 0) {
            blocker->unk00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&blocker->count, next, expected);
        } else {
            _InterlockedDecrement(&blocker->count);
        }
    }
}
}   // namespace f4m_140a6fc00

// @f4 0x140a6fd00
namespace f4m_140a6fd00 {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* DAT_145a64c40;
extern char DAT_145a65120;
extern char* DAT_1458cec18;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
Manager* FUN_140a6be80(void* table, char* name);
void FUN_140a724f0(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void FUN_140a6fd00(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    FUN_1400244d0(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a64c40)
            DAT_145a64c40 = FUN_140a6be80(&DAT_145a65120, DAT_1458cec18 + 0x10);
        FUN_140a724f0(&DAT_145a64c40->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a64c40)
            DAT_145a64c40 = FUN_140a6be80(&DAT_145a65120, DAT_1458cec18 + 0x10);
        FUN_140a724f0(&DAT_145a64c40->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_140a6fd00

// @f4 0x140a6fdd0
namespace f4m_140a6fdd0 {
struct BSTEventSinkHUDNotificationEvent;  // BSTEventSink<HUDNotificationEvent>

// BSTArray<BSTEventSink<HUDNotificationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDNotificationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDNotificationEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a6fdd0

// @f4 0x140a6fe00
namespace f4m_140a6fe00 {
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjective;  // BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjectivePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a6fe00

// @f4 0x140a6fe30
namespace f4m_140a6fe30 {
struct BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a6fe30

// @f4 0x140a6fe60
namespace f4m_140a6fe60 {
struct BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a6fe60

// @f4 0x140a6fe90
namespace f4m_140a6fe90 {
struct BSTEventSinkBSTValueRequestEventHUDTutorialTextEvent;  // BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDTutorialTextEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a6fe90

// @f4 0x140a6fec0
namespace f4m_140a6fec0 {
struct BSTEventSinkBSTValueRequestEventShowingExperienceEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingExperienceEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a6fec0

// @f4 0x140a6fef0
namespace f4m_140a6fef0 {
struct BSTEventSinkCanDisplayNextHUDObjective;  // BSTEventSink<CanDisplayNextHUDObjective>

// BSTArray<BSTEventSink<CanDisplayNextHUDObjective>*, BSTArrayHeapAllocator>
struct BSTEventSinkCanDisplayNextHUDObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCanDisplayNextHUDObjectivePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a6fef0

// @f4 0x140a6ff20
namespace f4m_140a6ff20 {
struct BSTEventSinkHUDExperienceUpdateEvent;  // BSTEventSink<HUDExperienceUpdateEvent>

// BSTArray<BSTEventSink<HUDExperienceUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDExperienceUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDExperienceUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a6ff20

// @f4 0x140a6ff50
namespace f4m_140a6ff50 {
struct BSTEventSinkHUDNotificationDisplayEvent;  // BSTEventSink<HUDNotificationDisplayEvent>

// BSTArray<BSTEventSink<HUDNotificationDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDNotificationDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDNotificationDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a6ff50

// @f4 0x140a6ff80
namespace f4m_140a6ff80 {
struct BSTEventSinkHUDObjectiveDisplayEvent;  // BSTEventSink<HUDObjectiveDisplayEvent>

// BSTArray<BSTEventSink<HUDObjectiveDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDObjectiveDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDObjectiveDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a6ff80

// @f4 0x140a6ffb0
namespace f4m_140a6ffb0 {
struct BSTEventSinkHUDTutorialTextEvent;  // BSTEventSink<HUDTutorialTextEvent>

// BSTArray<BSTEventSink<HUDTutorialTextEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDTutorialTextEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a6ffb0

// @f4 0x140a6ffe0
namespace f4m_140a6ffe0 {
// A BSTArray with the heap allocator: the allocator's block followed by the element count.
struct BSTHeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: reasoned name (BSTArray::clear: empties the array, optionally releasing its block)
void BSTHeapArray_Clear(BSTHeapArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_140a6ffe0

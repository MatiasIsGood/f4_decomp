// src/f4staging/f4blk_141270000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"

// @f4 0x14127e010
namespace f4m_14127e010 {
struct EntryFilter14127e010 { const uint8_t* acceptedType; void** receiver; };
void FUN_140011500(void* receiver, const void* const* entry);

int FUN_14127e010(const EntryFilter14127e010* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_140011500(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_14127e010

// @f4 0x14127e050
namespace f4m_14127e050 {
void FUN_1400115b0(void* apArg1);

int FUN_14127e050(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_14127e050

// @f4 0x14127e090
namespace f4m_14127e090 {
struct Form_14127e090
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_14127e090
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_14127e090** form);

struct Functor_14127e090
{
    const uint8_t* formType;
    Collector_14127e090** collector;

    uint32_t operator()(Form_14127e090** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_14127e090(Functor_14127e090* self, Form_14127e090** form)
{
    return (*self)(form);
}
}   // namespace f4m_14127e090

// @f4 0x14127e0c0
namespace f4m_14127e0c0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_14127e0c0(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_14127e0c0

// @f4 0x14127e420
namespace f4m_14127e420 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t unk08;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void FUN_141b0f450(void* mm, uint32_t* state);
void* FUN_141b0efd0(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* FUN_140b34630(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void AddItem(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::AddItem(void* arg) {
    void* ownerSub = &owner88->unk08;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0xf8, 0, false);
    ItemBase* item = mem ? FUN_140b34630(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127e420

// @f4 0x14127e580
namespace f4m_14127e580 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void FUN_141b0f450(void* mm, uint32_t* state);
void* FUN_141b0efd0(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* FUN_140b34ab0(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void FUN_14127e580(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_14127e580(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x168, 0, false);
    ItemBase* item = mem ? FUN_140b34ab0(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127e580

// @f4 0x14127e6e0
namespace f4m_14127e6e0 {
extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint32_t size, uint32_t alignment, bool aligned);

template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t field_04;
    void* data;
    char localBuffer[Size - 8];

    void* Data() { return (capacity & 0x80000000) ? &data : data; }
};

struct HitIndicatorParent {
    char field_00[8];
    char field_08[1];
};

class HitIndicator {
public:
    virtual void* Destroy(uint32_t flags);
};

HitIndicator* FUN_140a033f0(void* memory, void* parentField, void* arg);

struct IndicatorArray {
    BSTSmallArrayHeapAllocator<256> allocator;
    BSTArrayBase base;
};

struct ActiveArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct HitIndicatorOwner {
    char field_00[0x70];
    ActiveArray active;
    HitIndicatorParent* parent;
    char field_90[0x60];
    IndicatorArray indicators;
};

void FUN_14127e6e0(HitIndicatorOwner* owner, void* arg)
{
    void* parentField = owner->parent->field_08;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x4e0, 0, false);
    HitIndicator* indicator = memory ? FUN_140a033f0(memory, parentField, arg) : 0;

    IndicatorArray& list = owner->indicators;
    uint32_t index = list.base.AddUninitialized(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256> >(&list.allocator), list.allocator.capacity & 0x7fffffff, 8);
    HitIndicator** slot = &static_cast<HitIndicator**>(list.allocator.Data())[index];
    if (slot) {
        *slot = indicator;
    } else if (indicator) {
        indicator->Destroy(1);
    }
    HitIndicator* last = static_cast<HitIndicator**>(list.allocator.Data())[list.base.size - 1];

    ActiveArray& active = owner->active;
    uint32_t activeIndex = active.base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&active.allocator), active.allocator.capacity, 8);
    if (activeIndex != 0xFFFFFFFF) {
        HitIndicator** activeSlot = &static_cast<HitIndicator**>(active.allocator.data)[activeIndex];
        if (activeSlot) {
            *activeSlot = last;
        }
    }
}
}   // namespace f4m_14127e6e0

// @f4 0x14127e840
namespace f4m_14127e840 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void FUN_141b0f450(void* mm, uint32_t* state);
void* FUN_141b0efd0(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* FUN_140a06c00(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void FUN_14127e840(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_14127e840(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x218, 0, false);
    ItemBase* item = mem ? FUN_140a06c00(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127e840

// @f4 0x14127e9a0
namespace f4m_14127e9a0 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void FUN_141b0f450(void* mm, uint32_t* state);
void* FUN_141b0efd0(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* FUN_140a0e530(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void FUN_14127e9a0(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_14127e9a0(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x230, 0, false);
    ItemBase* item = mem ? FUN_140a0e530(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127e9a0

// @f4 0x14127eb00
namespace f4m_14127eb00 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void FUN_141b0f450(void* mm, uint32_t* state);
void* FUN_141b0efd0(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* FUN_140a1c990(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void FUN_14127eb00(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_14127eb00(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x588, 0, false);
    ItemBase* item = mem ? FUN_140a1c990(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127eb00

// @f4 0x14127ec60
namespace f4m_14127ec60 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void FUN_141b0f450(void* mm, uint32_t* state);
void* FUN_141b0efd0(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* FUN_140a23290(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void FUN_14127ec60(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_14127ec60(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x3e0, 0, false);
    ItemBase* item = mem ? FUN_140a23290(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127ec60

// @f4 0x14127edc0
namespace f4m_14127edc0 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void FUN_141b0f450(void* mm, uint32_t* state);
void* FUN_141b0efd0(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* FUN_140a23a10(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void FUN_14127edc0(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_14127edc0(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x630, 0, false);
    ItemBase* item = mem ? FUN_140a23a10(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127edc0

// @f4 0x14127ef20
namespace f4m_14127ef20 {
struct ItemBase {
    virtual void Delete(int flags);
};

struct OwnerObj {
    uint64_t unk00;
    uint64_t sub;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void FUN_141b0f450(void* mm, uint32_t* state);
void* FUN_141b0efd0(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* FUN_140a2b780(void* mem, void* ownerSub, void* arg);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void FUN_14127ef20(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_14127ef20(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x4d0, 0, false);
    ItemBase* item = mem ? FUN_140a2b780(mem, ownerSub, arg) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace f4m_14127ef20

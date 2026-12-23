// src/f4staging/f4blk_141280000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141280150
namespace f4m_141280150 {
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
ItemBase* FUN_140a83b30(void* mem, void* ownerSub, void* arg);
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

    void FUN_141280150(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_141280150(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x128, 0, false);
    ItemBase* item = mem ? FUN_140a83b30(mem, ownerSub, arg) : 0;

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
}   // namespace f4m_141280150

// @f4 0x1412802b0
namespace f4m_1412802b0 {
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
ItemBase* FUN_140a8a090(void* mem, void* ownerSub, void* arg);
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

    void FUN_1412802b0(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_1412802b0(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x7f8, 0, false);
    ItemBase* item = mem ? FUN_140a8a090(mem, ownerSub, arg) : 0;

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
}   // namespace f4m_1412802b0

// @f4 0x141280410
namespace f4m_141280410 {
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
ItemBase* FUN_140aa7360(void* mem, void* ownerSub, void* arg);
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

    void FUN_141280410(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_141280410(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x360, 0, false);
    ItemBase* item = mem ? FUN_140aa7360(mem, ownerSub, arg) : 0;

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
}   // namespace f4m_141280410

// @f4 0x141280570
namespace f4m_141280570 {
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
ItemBase* FUN_140ab1500(void* mem, void* ownerSub, void* arg);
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

    void FUN_141280570(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_141280570(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x5a8, 0, false);
    ItemBase* item = mem ? FUN_140ab1500(mem, ownerSub, arg) : 0;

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
}   // namespace f4m_141280570

// @f4 0x141280850
namespace f4m_141280850 {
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
ItemBase* FUN_140ad5170(void* mem, void* ownerSub, void* arg);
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

    void FUN_141280850(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_141280850(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x2d0, 0, false);
    ItemBase* item = mem ? FUN_140ad5170(mem, ownerSub, arg) : 0;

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
}   // namespace f4m_141280850

// @f4 0x1412809b0
namespace f4m_1412809b0 {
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
ItemBase* FUN_140ae0090(void* mem, void* ownerSub, void* arg);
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

    void FUN_1412809b0(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_1412809b0(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x120, 0, false);
    ItemBase* item = mem ? FUN_140ae0090(mem, ownerSub, arg) : 0;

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
}   // namespace f4m_1412809b0

// @f4 0x141280c00
namespace f4m_141280c00 {
// A fixed string handle: one pointer to the interned string data.
class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs);

    void* data;
};

// The block an array of fixed strings lives in.
struct FixedStringArray {
    BSFixedString* data;
};

// Constructs count strings at data[index], copying each one from value.
void FUN_141280c00(FixedStringArray* array, uint32_t index, uint32_t count, const BSFixedString& value)
{
    BSFixedString* slot = array->data + index;
    if (count == 0)
        return;

    uint64_t remaining = count;
    do {
        if (slot)
            slot->BSFixedString::BSFixedString(value);
        ++slot;
    } while (--remaining);
}
}   // namespace f4m_141280c00

// @f4 0x141280cb0
namespace f4m_141280cb0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141280cb0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141280cb0

// @f4 0x141280d00
namespace f4m_141280d00 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_141280d00(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141280d00

// @f4 0x141280d50
namespace f4m_141280d50 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141280d50(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141280d50

// @f4 0x141280da0
namespace f4m_141280da0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_141280da0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141280da0

// @f4 0x141280df0
namespace f4m_141280df0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141280df0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141280df0

// @f4 0x141280e40
namespace f4m_141280e40 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_141280e40(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141280e40

// @f4 0x141280e90
namespace f4m_141280e90 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141280e90(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141280e90

// @f4 0x141280ee0
namespace f4m_141280ee0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_141280ee0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141280ee0

// @f4 0x141280f30
namespace f4m_141280f30 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141280f30(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141280f30

// @f4 0x141280f80
namespace f4m_141280f80 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_141280f80(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141280f80

// @f4 0x141280fd0
namespace f4m_141280fd0 {
// src: PC_PDB_2019 0x141280fd0
// BSContainer::ForEachResult BSTObjectArena<ThrottleMessageData,BSTObjectArenaHeapAlloc,8>::ForEach<lambda>(lambda&)
// const (Game/Interface/Menus/HUDMenu.cpp): visits the queued throttle messages in order (pages of 8) until the
// functor stops; the lambda here flags whether a message with the given key is queued.

namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (ThrottleMessageData, reduced)
struct ThrottleMessageData
{
    const void* pKey;   // 00
    char unk08[0x10];
};

// src: PC_PDB_2019 (BSTObjectArenaHeapAlloc)
class BSTObjectArenaHeapAlloc
{
};

// src: PC_PDB_2019 (BSTObjectArena<T, Alloc, N>)
template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T Objects[N];
        Page* pNext;
    };

    template <class F>
    BSContainer::ForEachResult ForEach(F& aFunctor) const
    {
        Page* page = pHead;
        const T* item = (const T*)pCurrHeadPos;
        const T* pageEnd = page->Objects + N;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        unsigned int count = Size;
        while (count--) {
            if (result != BSContainer::kContinue)
                break;
            result = aFunctor(*item);
            ++item;
            if (item >= pageEnd) {
                page = page->pNext;
                if (page) {
                    item = page->Objects;
                    pageEnd = page->Objects + N;
                }
            }
        }
        return result;
    }

    Page* pHead;           // 00
    Page** ppTail;         // 08
    Page* pCurr;           // 10
    Page* pAvail;          // 18
    char* pCurrAddPos;     // 20
    char* pCurrHeadPos;    // 28
    unsigned int Size;     // 30
};

// The HUDMenu lambda: records whether the message with the captured key is queued.
struct FindKeyLambda141280fd0
{
    BSContainer::ForEachResult operator()(const ThrottleMessageData& data)
    {
        *found = data.pKey == *key;
        return *found ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool* found;           // 00
    const void* const* key; // 08
};

template BSContainer::ForEachResult
BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8>::ForEach<FindKeyLambda141280fd0>(
    FindKeyLambda141280fd0& aFunctor) const;
}   // namespace f4m_141280fd0

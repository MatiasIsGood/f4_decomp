// src/f4staging/f4blk_141270000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14127f080
namespace f4m_14127f080 {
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
ItemBase* FUN_140a2e380(void* mem, void* ownerSub, void* arg);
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

    void FUN_14127f080(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_14127f080(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x3e8, 0, false);
    ItemBase* item = mem ? FUN_140a2e380(mem, ownerSub, arg) : 0;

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
}   // namespace f4m_14127f080

// @f4 0x14127f1e0
namespace f4m_14127f1e0 {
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
ItemBase* FUN_140a0eae0(void* mem, void* ownerSub, void* arg);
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

    void FUN_14127f1e0(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_14127f1e0(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x1b0, 0, false);
    ItemBase* item = mem ? FUN_140a0eae0(mem, ownerSub, arg) : 0;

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
}   // namespace f4m_14127f1e0

// @f4 0x14127f340
namespace f4m_14127f340 {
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
ItemBase* FUN_140a349e0(void* mem, void* ownerSub, void* arg);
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

    void FUN_14127f340(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_14127f340(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x288, 0, false);
    ItemBase* item = mem ? FUN_140a349e0(mem, ownerSub, arg) : 0;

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
}   // namespace f4m_14127f340

// @f4 0x14127f4a0
namespace f4m_14127f4a0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern uint64_t DAT_142d87f38;
extern uint64_t DAT_142d87f88;
extern uint64_t DAT_142d47ad8;
extern uint64_t DAT_142c4a948;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);

struct InitParams_14127f4a0 {
    uint8_t unk00;                  
};

struct HudValueHolder_14127f4a0 {
    uint64_t unk00;                 
    uint64_t value;                 
};

struct Widget_14127f4a0 {
    void* vtable;                   
    uint8_t unk08[0x48];            
    void* colorSinkVtable;          
    uint8_t unk58[0xa0];            
    uint8_t lightSink;              
    uint8_t unkF9[0x17];            
};

const InitParams_14127f4a0& FUN_140a4f8e0();
void FUN_140a22a70(Widget_14127f4a0* component, const uint64_t* value, const char* name,
                   const InitParams_14127f4a0& params);
void FUN_1412825d0(void* sink);

struct FunctorLocal_14127f4a0 {
    void* vtable;                   
    void* allocator;                
};

struct SmallArray_14127f4a0 {
    uint32_t capacity : 31;         
    uint32_t inlineStorage : 1;     
    uint8_t unk04[4];               
    Widget_14127f4a0** data;        
    uint8_t unk10[0xf8];            
    BSTArrayBase base;              
};

struct HeapArray_14127f4a0 {
    Widget_14127f4a0** data;        
    uint32_t capacity;              
    uint8_t unk0c[4];               
    BSTArrayBase base;              
};

static inline Widget_14127f4a0** GetSmallData_14127f4a0(SmallArray_14127f4a0* array)
{
    return array->inlineStorage
        ? reinterpret_cast<Widget_14127f4a0**>(&array->data)
        : array->data;
}

static inline void ReleaseWidget_14127f4a0(Widget_14127f4a0* widget)
{
    typedef void (*ReleaseFn)(Widget_14127f4a0*, int);
    ((ReleaseFn*)widget->vtable)[0](widget, 1);
}

class HUDMenu {
    template <class T> void AddHUDObject(char const* apMemberName);

public:
    uint8_t m_00[0x70];
    HeapArray_14127f4a0 m_HUDObjects;          // +0x70
    HudValueHolder_14127f4a0* m_pValue;        // +0x88
    uint8_t m_90[0x60];
    SmallArray_14127f4a0 m_HUDObjects2;        // +0xf0
};

class HUDFlashLightWidget;

// src: PC_PDB_2019 0x14127f4a0
template <class T>
void HUDMenu::AddHUDObject(char const* apMemberName)
{
    uint64_t* pValue = &m_pValue->value;
    const char* objectName = apMemberName;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    Widget_14127f4a0* widget =
        (Widget_14127f4a0*)FUN_141b0efd0(&DAT_1438cc980, 0x110, 0, false);
    if (widget)
    {
        const InitParams_14127f4a0& params = FUN_140a4f8e0();
        FUN_140a22a70(widget, pValue, objectName, params);
        widget->vtable = &DAT_142d87f38;
        widget->colorSinkVtable = &DAT_142d87f88;
        FUN_1412825d0(&widget->lightSink);
    }
    else
        widget = 0;

    SmallArray_14127f4a0* widgets = &m_HUDObjects2;
    FunctorLocal_14127f4a0 functor;
    functor.vtable = &DAT_142d47ad8;
    functor.allocator = widgets;
    uint32_t index = widgets->base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
        widgets->capacity, 8);

    Widget_14127f4a0** slot = &GetSmallData_14127f4a0(widgets)[index];
    if (slot)
        *slot = widget;
    else if (widget)
        ReleaseWidget_14127f4a0(widget);

    Widget_14127f4a0* lastWidget = GetSmallData_14127f4a0(widgets)[widgets->base.size - 1];
    HeapArray_14127f4a0* objects = &m_HUDObjects;
    functor.vtable = &DAT_142c4a948;
    functor.allocator = objects;
    uint32_t secondIndex = objects->base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
        objects->capacity, 8);
    if (secondIndex != 0xFFFFFFFF)
    {
        Widget_14127f4a0** secondSlot = &objects->data[secondIndex];
        if (secondSlot)
            *secondSlot = lastWidget;
    }
}

template void HUDMenu::AddHUDObject<HUDFlashLightWidget>(char const* apMemberName);
}   // namespace f4m_14127f4a0

// @f4 0x14127f620
namespace f4m_14127f620 {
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
ItemBase* FUN_140a36cc0(void* mem, void* ownerSub, void* arg);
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

    void FUN_14127f620(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_14127f620(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x118, 0, false);
    ItemBase* item = mem ? FUN_140a36cc0(mem, ownerSub, arg) : 0;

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
}   // namespace f4m_14127f620

// @f4 0x14127f910
namespace f4m_14127f910 {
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
ItemBase* FUN_140a3dae0(void* mem, void* ownerSub, void* arg);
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

    void FUN_14127f910(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_14127f910(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x1e0, 0, false);
    ItemBase* item = mem ? FUN_140a3dae0(mem, ownerSub, arg) : 0;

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
}   // namespace f4m_14127f910

// @f4 0x14127fa70
namespace f4m_14127fa70 {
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
ItemBase* FUN_140a83dd0(void* mem, void* ownerSub, void* arg);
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

    void FUN_14127fa70(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_14127fa70(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x270, 0, false);
    ItemBase* item = mem ? FUN_140a83dd0(mem, ownerSub, arg) : 0;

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
}   // namespace f4m_14127fa70

// @f4 0x14127fbd0
namespace f4m_14127fbd0 {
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
ItemBase* FUN_140a764d0(void* mem, void* ownerSub, void* arg);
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

    void FUN_14127fbd0(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_14127fbd0(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x150, 0, false);
    ItemBase* item = mem ? FUN_140a764d0(mem, ownerSub, arg) : 0;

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
}   // namespace f4m_14127fbd0

// @f4 0x14127fd30
namespace f4m_14127fd30 {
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
ItemBase* FUN_140a81770(void* mem, void* ownerSub, void* arg);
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

    void FUN_14127fd30(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_14127fd30(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x4f0, 0, false);
    ItemBase* item = mem ? FUN_140a81770(mem, ownerSub, arg) : 0;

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
}   // namespace f4m_14127fd30

// @f4 0x14127fe90
namespace f4m_14127fe90 {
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
ItemBase* FUN_14127c450(void* mem, void* ownerSub, void* arg);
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

    void FUN_14127fe90(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_14127fe90(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x158, 0, false);
    ItemBase* item = mem ? FUN_14127c450(mem, ownerSub, arg) : 0;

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
}   // namespace f4m_14127fe90

// @f4 0x14127fff0
namespace f4m_14127fff0 {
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
ItemBase* FUN_140a84740(void* mem, void* ownerSub, void* arg);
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

    void FUN_14127fff0(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::FUN_14127fff0(void* arg) {
    void* ownerSub = &owner->sub;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x288, 0, false);
    ItemBase* item = mem ? FUN_140a84740(mem, ownerSub, arg) : 0;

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
}   // namespace f4m_14127fff0

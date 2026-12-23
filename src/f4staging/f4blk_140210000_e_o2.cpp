// src/f4staging/f4blk_140210000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x14021e1f0
namespace f4m_14021e1f0 {
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* heap, int* flag);
extern "C" void* FUN_141b0efd0(void* heap, size_t sz, uint32_t a3, uint32_t a4);
extern "C" __declspec(dllimport) __declspec(noreturn) void __cdecl DAT_142c17848();
extern "C" void* DAT_142c66808;

struct Lambda_14021e1f0 {
    uint64_t f0;
    uint64_t f8;
};

struct Impl_14021e1f0 {
    void* vftable;
    uint64_t f0;
    uint64_t f8;
};

struct Func_14021e1f0 {
    uint8_t unk00[0x18];
    Impl_14021e1f0* impl;

    Func_14021e1f0(const Lambda_14021e1f0& fn);
};

// src: PC_PDB_2019 0x14021e1f0
Func_14021e1f0::Func_14021e1f0(const Lambda_14021e1f0& fn) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Impl_14021e1f0* p = (Impl_14021e1f0*)FUN_141b0efd0(DAT_1438cc980, 0x20, 0, 0);
    if (!p) {
        DAT_142c17848();
    }
    p->vftable = &DAT_142c66808;
    p->f0 = fn.f0;
    p->f8 = fn.f8;
    impl = p;
}
}   // namespace f4m_14021e1f0

// @f4 0x14021e2b0
namespace f4m_14021e2b0 {
extern "C" {
    extern uint64_t DAT_1438cc980;
    extern int DAT_1438cce00;
    extern const void* const DAT_142c66948[];
    __declspec(dllimport, noreturn) void FUN_142c17848();
    void FUN_141b0f450(uint64_t* heap, int* state);
    void* FUN_141b0efd0(uint64_t* heap, size_t size, int alignment, int flags);
}

struct SourcePair_14021e2b0
{
    uint64_t first;      
    uint64_t second;     
};

struct FuncImpl_14021e2b0
{
    const void* const* vtable;   
    uint64_t unk08;              
    uint64_t unk10;              
};

struct CallableHolder_14021e2b0
{
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    FuncImpl_14021e2b0* callable;     
};

CallableHolder_14021e2b0* FUN_14021e2b0(CallableHolder_14021e2b0* holder, const SourcePair_14021e2b0* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FuncImpl_14021e2b0* impl = (FuncImpl_14021e2b0*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
    if (!impl)
        FUN_142c17848();

    impl->vtable = DAT_142c66948;
    impl->unk08 = source->first;
    impl->unk10 = source->second;
    holder->callable = impl;

    return holder;
}
}   // namespace f4m_14021e2b0

// @f4 0x14021e5b0
namespace f4m_14021e5b0 {
extern "C" {

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern const void* const DAT_142c66908[];
extern void (*DAT_142c17848)();

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, int alignment, int flags);

}

struct FuncImpl_14021e5b0 {
    const void* const* vtable;  
    uint64_t data0;             
    uint64_t data1;             
    uint64_t unk18;             
};

struct Source_14021e5b0 {
    uint64_t data0;  
    uint64_t data1;  
};

struct Container_14021e5b0 {
    uint64_t unk00;            
    uint64_t unk08;            
    uint64_t unk10;            
    FuncImpl_14021e5b0* func;  
};

Container_14021e5b0* FUN_14021e5b0(Container_14021e5b0* target, const Source_14021e5b0* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FuncImpl_14021e5b0* impl = (FuncImpl_14021e5b0*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
    if (impl == 0) {
        DAT_142c17848();
        __assume(0);
    }

    impl->vtable = DAT_142c66908;
    impl->data0 = source->data0;
    impl->data1 = source->data1;
    target->func = impl;
    return target;
}
}   // namespace f4m_14021e5b0

// @f4 0x14021e6e0
namespace f4m_14021e6e0 {
extern "C" uint64_t DAT_1438cc980;
extern "C" int DAT_1438cce00;
extern const void* const DAT_142c66788[];

namespace std {
    __declspec(dllimport, noreturn) void _Xbad_alloc();
}
extern "C" void FUN_141b0f450(uint64_t*, int*);
extern "C" void* FUN_141b0efd0(uint64_t*, size_t, int, int);

struct Source_14021e6e0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
};

struct Impl_14021e6e0 {
    const void* const* vtable;          
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
};

struct Holder_14021e6e0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    Impl_14021e6e0* impl;               
};

Holder_14021e6e0* FUN_14021e6e0(Holder_14021e6e0* holder, const Source_14021e6e0* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    Impl_14021e6e0* impl = (Impl_14021e6e0*)FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, 0);
    if (!impl)
        std::_Xbad_alloc();

    impl->vtable = DAT_142c66788;
    impl->unk08 = source->unk00;
    impl->unk10 = source->unk08;
    impl->unk18 = source->unk10;
    impl->unk20 = source->unk18;
    holder->impl = impl;
    return holder;
}
}   // namespace f4m_14021e6e0

// @f4 0x14021e7b0
namespace f4m_14021e7b0 {
// The local static's one-time guard and the object it guards.  src: modding community (game memory manager)
extern uint32_t DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

// Game allocator: this in rcx, byte count, alignment, aligned flag.
extern "C" void* FUN_141b0efd0(void* mgr, uint64_t bytes, uint32_t align, uint8_t aligned);
// Local-static initializer: object pointer and guard.
extern "C" void FUN_141b0f450(void* obj, uint32_t* guard);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// vtable of the std::function implementation stored in the block.  src: RTTI/vtable
extern void* DAT_142c669c8;

struct Lambda {
    void* a;
    void* b;
};

struct Holder {
    unsigned char pad[0x18];
    void* callback;
};

Holder* FUN_14021e7b0(Holder* self, Lambda* lambda)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* raw = FUN_141b0efd0(&DAT_1438cc980, 32, 0, 0);
    void* block = raw;
    if (!raw)
        std::_Xbad_alloc();

    *(void**)block = (void*)&DAT_142c669c8;
    ((void**)block)[1] = lambda->a;
    ((void**)block)[2] = lambda->b;
    self->callback = block;
    return self;
}
}   // namespace f4m_14021e7b0

// @f4 0x14021e9c0
namespace f4m_14021e9c0 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte item: a pointer and a 32-bit value.
struct ScrapPairItem {
    void* first;      // 00
    uint32_t second;  // 08

    ScrapPairItem(void* a_first, uint32_t a_second) : first(a_first), second(a_second) {}
};

// A scrap array of such items.
struct ScrapPairArray_14021e9c0 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t FUN_14021e9c0(void* a_first, uint32_t a_second);
};

// Appends an item built from the two values; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t ScrapPairArray_14021e9c0::FUN_14021e9c0(void* a_first, uint32_t a_second)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ScrapPairItem));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapPairItem*>(data)[index]) ScrapPairItem(a_first, a_second);
    return index;
}
}   // namespace f4m_14021e9c0

// @f4 0x14021ea30
namespace f4m_14021ea30 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte item: a pointer and a 32-bit value.
struct ScrapPairItem {
    void* first;      // 00
    uint32_t second;  // 08

    ScrapPairItem(void* a_first, uint32_t a_second) : first(a_first), second(a_second) {}
};

// A scrap array of such items.
struct ScrapPairArray_14021ea30 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t FUN_14021ea30(void* a_first, uint32_t a_second);
};

// Appends an item built from the two values; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t ScrapPairArray_14021ea30::FUN_14021ea30(void* a_first, uint32_t a_second)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ScrapPairItem));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapPairItem*>(data)[index]) ScrapPairItem(a_first, a_second);
    return index;
}
}   // namespace f4m_14021ea30

// @f4 0x14021eb60
namespace f4m_14021eb60 {
extern "C" void* FUN_14024b470(void* self);

struct Cls_14021eb60 {
    uint8_t unk00[0x38];
    uint32_t count;
};

struct RefCounted_14021eb60 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" uint32_t FUN_14021eb60(Cls_14021eb60* self, void** out)
{
    void* p = FUN_14024b470(self);
    if (p != nullptr) {
        *static_cast<void**>(p) = *out;
    }
    uint32_t result = self->count - 1;
    void* obj = *out;
    if (obj != nullptr) {
        RefCounted_14021eb60* rc = reinterpret_cast<RefCounted_14021eb60*>(static_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&rc->refCount, -1);
        if (((prev - 1) & 0x3FF) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return result;
}
}   // namespace f4m_14021eb60

// @f4 0x14021ebc0
namespace f4m_14021ebc0 {
struct RefCount_14021ebc0 {
    void** methods;
    volatile long references;

    void Release() {
        if (((_InterlockedExchangeAdd(&references, -1) - 1) & 0x3ff) == 0) {
            typedef void (*Destroy)(void*);
            reinterpret_cast<Destroy>(methods[1])(this);
        }
    }
};

struct Ref_14021ebc0 {
    char pad[0x20];
    RefCount_14021ebc0 count;

    void AddRef() { _InterlockedIncrement(&count.references); }
    void Release() { count.Release(); }
};

struct RefPtr_14021ebc0 { Ref_14021ebc0* p; };

struct Item_14021ebc0 {
    Ref_14021ebc0* ref;     // 0x00
    float value;            // 0x08
    uint32_t pad0c;
    int flags;              // 0x10
    uint32_t pad14;
};

class Array_14021ebc0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;

    uint32_t FUN_14021ebc0(RefPtr_14021ebc0* item, float value, int flags);
};

uint32_t Array_14021ebc0::FUN_14021ebc0(RefPtr_14021ebc0* item, float value, int flags)
{
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(Item_14021ebc0));
    if (index != 0xffffffff)
    {
        Ref_14021ebc0* p = item->p;
        if (p)
            p->AddRef();
        Item_14021ebc0* slot = &((Item_14021ebc0*)data)[index];
        if (slot)
        {
            slot->value = value;
            slot->ref = p;
            slot->flags = flags;
        }
        if (p)
            p->Release();
    }
    if (item->p)
        item->p->Release();
    return index;
}
}   // namespace f4m_14021ebc0

// @f4 0x14021ecb0
namespace f4m_14021ecb0 {
struct ScrapHeap;

// Array block taken from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    virtual void v00();    // +0x00 vtable
    void** data;           // +0x08
    uint32_t capacity;     // +0x10
};

// Handle-counted part of a tracked object: reference count in the low ten bits of a flags word.
class HandleRefObject
{
public:
    virtual ~HandleRefObject();    // vtable slot 0
    virtual void DeleteThis();     // vtable slot 1

    volatile long refCountAndFlags;    // +0x08

    void IncRef() { _InterlockedIncrement(&refCountAndFlags); }
    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCountAndFlags, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

// Tracked object: the counted part sits behind 0x20 bytes of object data.
class TrackedObject
{
public:
    void* unknown00;             // +0x00
    void* unknown08;             // +0x08
    void* unknown10;             // +0x10
    void* unknown18;             // +0x18
    HandleRefObject counted;     // +0x20
};

// BSTArray<TrackedObject*, BSScrapArrayAllocator>: allocator at +0, element count at +0x18.
class TrackedArray : BSScrapArrayAllocator
{
public:
    BSTArrayBase base;    // +0x18

    uint32_t FUN_14021ecb0(TrackedObject** value);
};

// Stores the counted pointer in a new element and hands its reference over to the array.
uint32_t TrackedArray::FUN_14021ecb0(TrackedObject** value)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(TrackedObject*));
    if (index != (uint32_t)-1) {
        TrackedObject* object = *value;
        if (object)
            object->counted.IncRef();
        TrackedObject** slot = reinterpret_cast<TrackedObject**>(data) + index;
        if (slot != nullptr) {
            *slot = object;
            if (object)
                object->counted.IncRef();
        }
        if (object)
            object->counted.DecRef();
    }
    if (*value)
        (*value)->counted.DecRef();
    return index;
}
}   // namespace f4m_14021ecb0

// @f4 0x14021ee30
namespace f4m_14021ee30 {
struct ScratchHeap;
struct EntryPage;
struct QueueEntry;

struct PagedEntryList {
    ScratchHeap* heap;
    EntryPage* firstPage;
    EntryPage* tailPage;
    EntryPage* activePage;
    EntryPage* recycledPages;
    QueueEntry** writeCursor;
    QueueEntry** readCursor;
    uint32_t count;
};

struct EntryLocation {
    QueueEntry** slot;
};

uint32_t FUN_140220fe0(const PagedEntryList*, QueueEntry* const& entry, EntryLocation* location);
QueueEntry** FUN_14024b470(PagedEntryList*);

uint32_t FUN_14021ee30(PagedEntryList* list, QueueEntry* const& entry)
{
    EntryLocation location;
    uint32_t index = FUN_140220fe0(list, entry, &location);
    if (index == UINT32_MAX) {
        index = list->count;
        QueueEntry** slot = FUN_14024b470(list);
        if (slot)
            *slot = entry;
    }
    return index;
}
}   // namespace f4m_14021ee30

// @f4 0x14021ee80
namespace f4m_14021ee80 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t FUN_14021ee80(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace f4m_14021ee80

// @f4 0x14021ef30
namespace f4m_14021ef30 {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t FUN_14021ef30(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace f4m_14021ef30

// @f4 0x14021efe0
namespace f4m_14021efe0 {
uint64_t FUN_140221440(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_14024b500(uint64_t);

uint64_t FUN_14021efe0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t callResult1 = FUN_140221440(arg1, arg2, arg3, arg4);
    if (!(static_cast<uint32_t>(callResult1) != 0xffffffffu)) {
        const uint64_t callResult2 = FUN_14024b500(arg1);
        if (!(callResult2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2);
            *reinterpret_cast<uint32_t*>(callResult2) = value3;
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
            *reinterpret_cast<uint32_t*>(callResult2 + 0x4) = value5;
            const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
            *reinterpret_cast<uint32_t*>(callResult2 + 0x8) = value7;
            const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
            return static_cast<uint64_t>((value9 - 1));
        }
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        return static_cast<uint64_t>((value3 - 1));
    }
    return callResult1;
}
}   // namespace f4m_14021efe0

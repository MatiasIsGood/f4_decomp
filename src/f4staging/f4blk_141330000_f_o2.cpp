// src/f4staging/f4blk_141330000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14133f050
namespace f4m_14133f050 {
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

void FUN_140b459f0(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_14133f050(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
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
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            FUN_140b459f0(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_14133f050

// @f4 0x14133f1f0
namespace f4m_14133f1f0 {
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

void FUN_140b14850(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_14133f1f0(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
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
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            FUN_140b14850(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_14133f1f0

// @f4 0x14133f390
namespace f4m_14133f390 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90ba8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_3f5623e42efbb25feab69a80646642a1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_3f5623e4_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90ba8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14133f390

// @f4 0x14133f420
namespace f4m_14133f420 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90c28;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_55872eda7971030057a292dfb64e1621>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_55872eda_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90c28;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14133f420

// @f4 0x14133f4a0
namespace f4m_14133f4a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90be8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_756bd23804314ebe6f44aa82db90dd5f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_756bd238_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90be8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14133f4a0

// @f4 0x14133f530
namespace f4m_14133f530 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_3f5623e4...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda3f5623e4FuncImpl
{
    virtual Lambda3f5623e4FuncImpl* _Copy(void* where) = 0;
    virtual Lambda3f5623e4FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda3f5623e4FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda3f5623e4FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14133f530

// @f4 0x14133f590
namespace f4m_14133f590 {
struct ManagedObject;
struct ObjectDispatch
{
    void* baseMethods[5];
    void (*destroy)(ManagedObject* object, uint32_t flags);
};
struct ManagedObject
{
    ObjectDispatch* dispatch;
};

struct MemoryManager;
struct ObjectHeap;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
ObjectHeap* FUN_141b0e470(MemoryManager* manager);
void FUN_141b14580(ObjectHeap* heap, ManagedObject* object);

void FUN_14133f590(ManagedObject* object, bool releaseStorage)
{
    object->dispatch->destroy(object, 0);
    if (releaseStorage)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), object);
    }
}
}   // namespace f4m_14133f590

// @f4 0x14133f5f0
namespace f4m_14133f5f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_756bd238...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda756bd238FuncImpl
{
    virtual Lambda756bd238FuncImpl* _Copy(void* where) = 0;
    virtual Lambda756bd238FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda756bd238FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda756bd238FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14133f5f0

// @f4 0x14133f650
namespace f4m_14133f650 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1413380f0(void*);

void FUN_14133f650(Object* apArg1)
{
    FUN_1413380f0(&apArg1->m8);
}
}   // namespace f4m_14133f650

// @f4 0x14133f660
namespace f4m_14133f660 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141338f40(void*);

void FUN_14133f660(Object* apArg1)
{
    FUN_141338f40(&apArg1->m8);
}
}   // namespace f4m_14133f660

// @f4 0x14133f670
namespace f4m_14133f670 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141338390(void*);

void FUN_14133f670(Object* apArg1)
{
    FUN_141338390(&apArg1->m8);
}
}   // namespace f4m_14133f670

// @f4 0x14133f680
namespace f4m_14133f680 {
void* FUN_14133f680(void* value)
{
    return value;
}
}   // namespace f4m_14133f680

// @f4 0x14133f690
namespace f4m_14133f690 {
void* FUN_14133f690(void* value)
{
    return value;
}
}   // namespace f4m_14133f690

// @f4 0x14133f6a0
namespace f4m_14133f6a0 {
void* FUN_14133f6a0(void* value)
{
    return value;
}
}   // namespace f4m_14133f6a0

// @f4 0x14133f6b0
namespace f4m_14133f6b0 {
void* FUN_14133f6b0(void* value)
{
    return value;
}
}   // namespace f4m_14133f6b0

// @f4 0x14133f6c0
namespace f4m_14133f6c0 {
void* FUN_14133f6c0(void* value)
{
    return value;
}
}   // namespace f4m_14133f6c0

// @f4 0x14133f6d0
namespace f4m_14133f6d0 {
void* FUN_14133f6d0(void* value)
{
    return value;
}
}   // namespace f4m_14133f6d0

// @f4 0x14133f6e0
namespace f4m_14133f6e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14133f6e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14133f6e0

// @f4 0x14133f6f0
namespace f4m_14133f6f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14133f6f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14133f6f0

// @f4 0x14133f700
namespace f4m_14133f700 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14133f700(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14133f700

// @f4 0x14133f710
namespace f4m_14133f710 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90ba8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_3f5623e42efbb25feab69a80646642a1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_3f5623e4_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90ba8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14133f710

// @f4 0x14133f7a0
namespace f4m_14133f7a0 {
// src: RTTI -- std::_Func_impl<lambda_55872eda7971030057a292dfb64e1621,
// BSTThreadScrapSTLAllocator, ...>::_Copy, virtual function slot 1.
extern "C" {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
extern char DAT_142d90c28[];
void FUN_141b0f450(void* manager, uint32_t* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* allocator, uint32_t bytes, uint32_t alignment);
}

struct FuncImpl {
    void* vtable;
    uint64_t callable0;
    uint64_t callable1;
    uint64_t allocator;
};

typedef volatile uint32_t shared_word;

FuncImpl* FuncImpl_Copy(FuncImpl* self, FuncImpl* where)
{
    uint32_t scratch = 0;
    *(shared_word*)&scratch = 0;
    if (where == nullptr) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* heap = FUN_141b0e470(&DAT_1438cc980);
        where = static_cast<FuncImpl*>(FUN_141b13f70(heap, sizeof(FuncImpl), 8));
    }
    if (where) {
        where->vtable = DAT_142d90c28;
        where->callable0 = self->callable0;
        where->callable1 = self->callable1;
    }
    (void)scratch;
    return where;
}
}   // namespace f4m_14133f7a0

// @f4 0x14133f820
namespace f4m_14133f820 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90be8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_756bd23804314ebe6f44aa82db90dd5f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_756bd238_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90be8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14133f820

// @f4 0x14133f8b0
namespace f4m_14133f8b0 {
// src: reasoned name

extern unsigned char DAT_14380fb00[];

void* FUN_14133f8b0()
{
    return DAT_14380fb00;
}
}   // namespace f4m_14133f8b0

// @f4 0x14133f8c0
namespace f4m_14133f8c0 {
// src: reasoned name

extern unsigned char DAT_14380fb80[];

void* FUN_14133f8c0()
{
    return DAT_14380fb80;
}
}   // namespace f4m_14133f8c0

// @f4 0x14133f8d0
namespace f4m_14133f8d0 {
// src: reasoned name

extern unsigned char DAT_14380fb40[];

void* FUN_14133f8d0()
{
    return DAT_14380fb40;
}
}   // namespace f4m_14133f8d0

// @f4 0x14133f8e0
namespace f4m_14133f8e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_14133f8e0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_14133f8e0

// @f4 0x14133f930
namespace f4m_14133f930 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_14133f930(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_14133f930

// @f4 0x14133f980
namespace f4m_14133f980 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_14133f980(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_14133f980

// @f4 0x14133f9f0
namespace f4m_14133f9f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_14133f9f0(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_14133f9f0

// @f4 0x14133fa40
namespace f4m_14133fa40 {
struct MemoryManager;
struct ThreadScratchHeap;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
ThreadScratchHeap* FUN_141b0e470(MemoryManager* manager);
void FUN_141b14580(ThreadScratchHeap* heap, void* allocation);

struct ScratchAllocator
{
    void FUN_14133fa40(void* allocation);
};

void ScratchAllocator::FUN_14133fa40(void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ThreadScratchHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b14580(heap, allocation);
}
}   // namespace f4m_14133fa40

// @f4 0x14133fa90
namespace f4m_14133fa90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_14133fa90(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_14133fa90

// @f4 0x14133fc10
namespace f4m_14133fc10 {
extern unsigned __int64 DAT_1458d3308;

// src: PDB 1.10.155  BSStorage::PrepareStreamBuffer
unsigned int __fastcall FUN_140466520(void* aStorage, unsigned int aSize);

// src: PDB 1.10.155  BSScript::IVirtualMachine, refCount at 8
struct IVirtualMachine {
    virtual ~IVirtualMachine();
    long refCount;
};

// src: PDB 1.10.155  GameVM singleton instance holder
struct GameVMHolder {
    unsigned char pad[0xb0];
    IVirtualMachine* pVM;
};

// src: PDB 1.10.155  BSStorageDefs::StreamBuffer
struct StreamBuffer {
    unsigned __int64 Capacity;
    void* Buffer;
    unsigned __int8* pHead;
};

// src: PDB 1.10.155  BSStorage, stream buffer at 0x10, UseStreamBuffer at 0x18
struct BSStorage {
    virtual ~BSStorage();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual unsigned int Write(unsigned __int64 aSize, const void* aData);
    unsigned int uiRefCount;
    StreamBuffer* pStreamBuffer;
    bool UseStreamBuffer;
};

// src: PDB 1.10.155  GameScript::Internal::LatentPathingCallback
struct LatentPathingCallback {
    unsigned int uiStackID;
    IVirtualMachine* pVM;
};

// src: PDB 1.10.155  GameScript::Internal::LatentPathingCallback::Save
bool __fastcall FUN_14133fc10(LatentPathingCallback* thisptr, BSStorage* arkStorage)
{
    IVirtualMachine* vm = nullptr;
    IVirtualMachine* current = ((GameVMHolder*)DAT_1458d3308)->pVM;
    if (current)
    {
        vm = current;
        _InterlockedIncrement(&current->refCount);
    }

    bool success;
    if (thisptr->pVM != vm)
        goto fail;
    {
        bool useBuffer = arkStorage->UseStreamBuffer;
        unsigned int stackID = thisptr->uiStackID;
        if (useBuffer && arkStorage->pStreamBuffer)
        {
            if (FUN_140466520(arkStorage, 4) != 0)
                goto fail;
            StreamBuffer* buf = arkStorage->pStreamBuffer;
            success = true;
            *(unsigned int*)buf->pHead = stackID;
            buf->pHead += 4;
        }
        else
        {
            if (arkStorage->Write(4, &stackID) != 0)
                goto fail;
            success = true;
        }
        goto release;
    }
fail:
    success = false;
release:
    if (vm && _InterlockedDecrement(&vm->refCount) == 0)
        delete vm;
    return success;
}
}   // namespace f4m_14133fc10

// @f4 0x14133fcd0
namespace f4m_14133fcd0 {
// Reference-counted object: polymorphic (vptr at +0x00, deleting destructor in
// slot 0) with an interlocked count at +0x08.
class RefObject_14133fcd0
{
public:
    virtual ~RefObject_14133fcd0();
    volatile long refCount; // 0x08
};

// Object reached through the global pointer at DAT_1458d3308; only the
// pointer field at +0xB0 is read here.
struct GlobalHolder_1458d3308
{
    void* unk00;  // 0x00
    void* unk08;  // 0x08
    void* unk10;  // 0x10
    void* unk18;  // 0x18
    void* unk20;  // 0x20
    void* unk28;  // 0x28
    void* unk30;  // 0x30
    void* unk38;  // 0x38
    void* unk40;  // 0x40
    void* unk48;  // 0x48
    void* unk50;  // 0x50
    void* unk58;  // 0x58
    void* unk60;  // 0x60
    void* unk68;  // 0x68
    void* unk70;  // 0x70
    void* unk78;  // 0x78
    void* unk80;  // 0x80
    void* unk88;  // 0x88
    void* unk90;  // 0x90
    void* unk98;  // 0x98
    void* unkA0;  // 0xA0
    void* unkA8;  // 0xA8
    RefObject_14133fcd0* fieldB0; // 0xB0
};

extern GlobalHolder_1458d3308* DAT_1458d3308;

// Holder: stored int at +0x00, raw counted pointer at +0x08.
struct Holder_14133fcd0
{
    int value;                    // 0x00
    RefObject_14133fcd0* ptr;     // 0x08
};

// Interface passed as arg2; only slot 4 (byte offset 0x20) is reached.
struct Interface_14133fcd0
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual int v04(int mode, int* out);
};

// Assigns the global's counted object into self, then asks arg2 for a value.
bool FUN_14133fcd0(Holder_14133fcd0* self, Interface_14133fcd0* arg2)
{
    RefObject_14133fcd0* old = self->ptr;
    RefObject_14133fcd0* np = DAT_1458d3308->fieldB0;

    if (np != old)
    {
        if (np != nullptr)
            _InterlockedIncrement(&np->refCount);
        self->ptr = np;
        if (old != nullptr && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }

    int out;
    int r = arg2->v04(4, &out);
    if (r == 0)
        self->value = out;
    return r == 0;
}
}   // namespace f4m_14133fcd0

// @f4 0x14133fe10
namespace f4m_14133fe10 {
void FUN_141342150(char*, char*);
void FUN_1413410e0(char*);
extern char DAT_142d90c70[];
extern char DAT_142d90c88[];
extern char* DAT_145aa4700;
extern char* DAT_145adcf30;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14133fe10(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d90c88;
    char* value1 = DAT_145aa4700;
    if (value1 != 0) {
        FUN_141342150((value1 + 0x10), arg0);
    }
    FUN_1413410e0((arg0 + 0x20));
    *reinterpret_cast<char**>(arg0) = DAT_142d90c70;
    DAT_145adcf30 = 0;
}
}   // namespace f4m_14133fe10

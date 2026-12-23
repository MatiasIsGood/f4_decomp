// src/f4staging/f4blk_142760000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x14276c080
namespace f4m_14276c080 {
struct HashMap_14276c080
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_142757270(HashMap_14276c080* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_142769570(HashMap_14276c080* map);

void FUN_14276c080(HashMap_14276c080* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_142757270(map, map->entries, keyHash, key, value, &result))
        FUN_142769570(map);
}
}   // namespace f4m_14276c080

// @f4 0x14276c150
namespace f4m_14276c150 {
struct Source_14276c150 {
    void* ref;    // 00
    void* extra;  // 08
};
struct Table_14276c150 {
    void* refs[6];     // 00
    void* extras[7];   // 30
};
void FUN_1426ed160(void* ref);

// Stores the source in slot index: a new reference in the first table, its extra in the second (shifted by one).
void FUN_14276c150(Table_14276c150* table, uint32_t index, const Source_14276c150* source)
{
    void** slot = &table->refs[index];
    if (slot) {
        *slot = source->ref;
        if (source->ref) {
            FUN_1426ed160(source->ref);
        }
    }
    table->extras[index + 1] = source->extra;
}
}   // namespace f4m_14276c150

// @f4 0x14276c200
namespace f4m_14276c200 {
struct BSScript_Internal_CodeTasklet;  // BSScript::Internal::CodeTasklet
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b112d0(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11360(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSScript::Internal::CodeTasklet*, BSScrapArrayAllocator>
struct BSScript_Internal_CodeTaskletPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSScript_Internal_CodeTaskletPtrArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b112d0(this, newSize, sizeof(BSScript_Internal_CodeTasklet*));
        } else {
            result = FUN_141b11360(this, newSize, size, 0, 0, sizeof(BSScript_Internal_CodeTasklet*));
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14276c200

// @f4 0x14276c3c0
namespace f4m_14276c3c0 {
extern "C" {
    void FUN_14275cf90(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint32_t unk_field_8;
    uint32_t unk_field_c;
    uint64_t unk_field_10;
};

struct SourceObject {
    uint64_t unk_field_0;
    uint32_t unk_field_8;
    uint32_t unk_field_c;
    uint64_t unk_field_10;
};

void FUN_14276c3c0(TargetObject* self, SourceObject* source) {
    TargetObject* target_plus_8 = (TargetObject*)((uint8_t*)self + 8);
    
    FUN_14275cf90(target_plus_8);
    
    uint32_t val = source->unk_field_8;
    ((uint32_t*)target_plus_8)[2] = val; 
    
    
    
    
    
    
    
    
    
}
}   // namespace f4m_14276c3c0

// @f4 0x14276c4a0
namespace f4m_14276c4a0 {
// A reference-counted handle to a shared engine object.  src: RTTI
struct SharedHandle {
    void* object;
};

// Source record: a shared handle followed by a small integral tag.
struct SourceRecord {
    SharedHandle handle;   // offset 0
    uint32_t tag;          // offset 8
};

// The owned portion of a destination record.
struct Payload {
    SharedHandle handle;   // offset 0
    uint32_t tag;          // offset 8
};

struct TargetRecord;

// Releases the old handle in *target, retains the handle in *source and stores it.
// src: modding community
void FUN_14275cf90(SharedHandle* target, SourceRecord* source);

// Destination record: a prefix field followed by the owned payload.
// src: modding community
struct TargetRecord {
    void* prefix;          // offset 0
    Payload payload;       // offset 8

    void FUN_14276c4a0(SourceRecord* source);
};

void TargetRecord::FUN_14276c4a0(SourceRecord* source) {
    Payload* owned = &payload;
    FUN_14275cf90(&owned->handle, source);
    owned->tag = source->tag;
}
}   // namespace f4m_14276c4a0

// @f4 0x14276c550
namespace f4m_14276c550 {
// Shifts the slots above index up by one in both 64-bit arrays.
void FUN_14276c550(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_14276c550

// @f4 0x14276c5c0
namespace f4m_14276c5c0 {
extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* apManager, int32_t* apInitState);
void FUN_141b0f2e0(void* apManager, void* apMemory, bool abAligned);
void FUN_142703a20(void* apStack);

namespace BSScript {

struct Stack {
    volatile long uiRefCount;
};

struct StackPtr {
    Stack* pObject;

    void Release() {
        Stack* p = pObject;
        if (p) {
            if (_InterlockedDecrement(&p->uiRefCount) == 0) {
                FUN_142703a20(p);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, p, false);
            }
        }
    }
};

struct IVirtualMachine {
    virtual void Pad00();
    virtual void Pad01();
    virtual void Pad02();
    virtual void Pad03();
    virtual void Pad04();
    virtual void Pad05();
    virtual void Pad06();
    virtual void Pad07();
    virtual void Pad08();
    virtual void Pad09();
    virtual void Pad0A();
    virtual void Pad0B();
    virtual void Pad0C();
    virtual void Pad0D();
    virtual void Pad0E();
    virtual void Pad0F();
    virtual void Pad10();
    virtual void Pad11();
    virtual bool FindStack(uint32_t auiStackID, StackPtr& arOut);
};

namespace Internal {

class VirtualMachine {
public:
    void* pPad00[3];
    IVirtualMachine kVM;

    bool StackExists(uint32_t auiStackID);
};

// src: PC_PDB_2019 0x14276c5c0
bool VirtualMachine::StackExists(uint32_t auiStackID)
{
    StackPtr kTemp;
    kTemp.pObject = 0;
    bool bResult = kVM.FindStack(auiStackID, kTemp);
    kTemp.Release();
    return bResult;
}

}
}
}   // namespace f4m_14276c5c0

// @f4 0x14276c670
namespace f4m_14276c670 {
namespace BSScript
{
    namespace Internal
    {
        struct FunctionMessage;
    }
}

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& aMessage) = 0;
    virtual bool TryPush(const T& aMessage) = 0;
    virtual bool Pop(T& aMessage) = 0;
    virtual bool TryPop(T& aMessage) = 0;
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T>
{
public:
    virtual bool TryPop(T& aMessage);
protected:
    virtual bool DoTryPush(const T& aMessage) = 0;
    virtual bool DoTryPop(T& aMessage) = 0;

    bool TryLock() { bool bLocked = _InterlockedCompareExchange((long*)&uiLock, 1, 0) == 0; return bLocked; }
    void Unlock() { _InterlockedCompareExchange((long*)&uiLock, 0, 1); }

    unsigned int uiLock;       // 0x08
};

// src: PC_PDB_2019 0x14276c670
template <>
bool BSTCommonMessageQueue<BSScript::Internal::FunctionMessage>::TryPop(BSScript::Internal::FunctionMessage& aMessage)
{
    bool bResult = false;
    if (TryLock())
    {
        _mm_mfence();
        bResult = DoTryPop(aMessage);
        _mm_mfence();
        Unlock();
    }
    return bResult;
}
}   // namespace f4m_14276c670

// @f4 0x14276c6d0
namespace f4m_14276c6d0 {
extern "C" void* FUN_142767b00(void* ring);
extern "C" void FUN_14275d2c0(void* self, void* ptr);
extern "C" void FUN_14275cc00(void* self);
extern "C" void FUN_142761ed0(void* self, void* ptr);

struct Cls_14276c6d0 {
    uint8_t unk00[0x1c80];
    void* unk_1c80;
};

struct RefCounted_14276c6d0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool FUN_14276c6d0(Cls_14276c6d0* self, void* arg)
{
    void* ring = self->unk_1c80;
    void* ptr;
    if (ring != nullptr) {
        ptr = FUN_142767b00(reinterpret_cast<uint8_t*>(ring) + 0x800);
    } else {
        ptr = nullptr;
    }
    bool result = ptr != nullptr;
    if (result) {
        FUN_14275d2c0(arg, ptr);
        void* newRef = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ptr) + 8);
        void* oldRef = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 8);
        if (newRef != oldRef) {
            if (newRef != nullptr) {
                RefCounted_14276c6d0* nrc = reinterpret_cast<RefCounted_14276c6d0*>(newRef);
                _InterlockedIncrement(&nrc->refCount);
            }
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 8) = newRef;
            if (oldRef != nullptr) {
                RefCounted_14276c6d0* rc = reinterpret_cast<RefCounted_14276c6d0*>(oldRef);
                long old = _InterlockedExchangeAdd(&rc->refCount, -1);
                long val = old - 1;
                if (val == 0) {
                    void** vtbl = *reinterpret_cast<void***>(oldRef);
                    reinterpret_cast<void(*)(void*, int)>(vtbl[0])(oldRef, 1);
                }
            }
        }
        FUN_14275cc00(ptr);
        void* ring2 = self->unk_1c80;
        FUN_142761ed0(reinterpret_cast<uint8_t*>(ring2) + 0x1200, ptr);
    }
    return result;
}
}   // namespace f4m_14276c6d0

// @f4 0x14276c790
namespace f4m_14276c790 {
namespace BSScript { namespace Internal { struct FunctionMessage; } }

struct BSTCommonMessageQueue_FunctionMessage_Vtbl;

class BSTCommonMessageQueue_FunctionMessage {
public:
    virtual ~BSTCommonMessageQueue_FunctionMessage();
    virtual void Push(const BSScript::Internal::FunctionMessage& aMessage);
    virtual bool TryPush(const BSScript::Internal::FunctionMessage& aMessage);
    virtual void Pop(BSScript::Internal::FunctionMessage& aMessage);
    virtual bool TryPop(BSScript::Internal::FunctionMessage& aMessage);
    virtual bool DoTryPush(const BSScript::Internal::FunctionMessage& aMessage);

    volatile long uiLock;
};

struct BSTCommonMessageQueue_FunctionMessage_Vtbl {
    void* slots[5];
    bool (*DoTryPush)(BSTCommonMessageQueue_FunctionMessage* self, const BSScript::Internal::FunctionMessage& aMessage);
};

// src: PC_PDB_2019 0x14276c790
bool BSTCommonMessageQueue_FunctionMessage::TryPush(const BSScript::Internal::FunctionMessage& aMessage)
{
    bool result = false;
    bool acquired = _InterlockedCompareExchange(&uiLock, 1, 0) == 0;
    if (acquired) {
        _mm_mfence();
        result = DoTryPush(aMessage);
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace f4m_14276c790

// @f4 0x14276c7f0
namespace f4m_14276c7f0 {
extern "C" void* FUN_142767b00(void* self);
extern "C" void FUN_142761ed0(void* self, void* ptr);

struct Cls_14276c7f0 {
    uint8_t unk00[0x1c80];
    void* unk1c80;
};

struct RefCounted_14276c7f0 {
    volatile long refCount;
};

struct RefCountedB_14276c7f0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Pair_14276c7f0 {
    RefCounted_14276c7f0* first;
    RefCountedB_14276c7f0* second;
};

extern "C" bool FUN_14276c7f0(Cls_14276c7f0* self, Pair_14276c7f0* src)
{
    void* rcx = static_cast<uint8_t*>(self->unk1c80) + 0x1200;
    void* rax = FUN_142767b00(rcx);
    void* rdx = rax;
    bool dil = (rax != nullptr);
    if (dil) {
        if (rax != nullptr) {
            RefCounted_14276c7f0* a = src->first;
            *reinterpret_cast<RefCounted_14276c7f0**>(rdx) = a;
            RefCounted_14276c7f0* a2 = src->first;
            if (a2 != nullptr) {
                _InterlockedIncrement(&a2->refCount);
            }
            RefCountedB_14276c7f0* b = src->second;
            *reinterpret_cast<RefCountedB_14276c7f0**>(reinterpret_cast<uint8_t*>(rdx) + 8) = b;
            RefCountedB_14276c7f0* b2 = src->second;
            if (b2 != nullptr) {
                _InterlockedIncrement(&b2->refCount);
            }
        } else {
            rdx = nullptr;
        }
        void* rcx2 = static_cast<uint8_t*>(self->unk1c80) + 0x800;
        FUN_142761ed0(rcx2, rdx);
    }
    return dil;
}
}   // namespace f4m_14276c7f0

// @f4 0x14276c890
namespace f4m_14276c890 {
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

void FUN_14270d040(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_14276c890(EventSinkLists* source, void* sink)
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
            FUN_14270d040(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_14276c890

// @f4 0x14276ca30
namespace f4m_14276ca30 {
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

void FUN_14276a150(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_14276ca30(EventSinkLists* source, void* sink)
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
            FUN_14276a150(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_14276ca30

// @f4 0x14276cbd0
namespace f4m_14276cbd0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307fbd8;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b16391e4ab5327cbdd6c720c787ed6c8>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_b16391e4_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_14307fbd8;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_14276cbd0

// @f4 0x14276cc50
namespace f4m_14276cc50 {
// A reference slot holding one managed object.  src: reasoned name
struct ManagedSlot {
    void* object;   // +0x00
};

extern "C" MemoryManager DAT_1438cc980;
extern "C" int DAT_1438cce00;

// Destroys the tracked member and returns the object to the engine heap.
// src: reasoned name
extern "C" void FUN_1426f0960(void* member);
extern "C" void FUN_141b0f450(MemoryManager* manager, int* state);

// Releases the slot's object, taking the heap lock when it is not already held.
// src: reasoned name
void Slot_Release(ManagedSlot* self)
{
    void* object = self->object;
    if (!object)
        return;
    FUN_1426f0960((char*)object + 8);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(object, false);
}
}   // namespace f4m_14276cc50

// @f4 0x14276cca0
namespace f4m_14276cca0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b16391e4...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdab16391e4FuncImpl
{
    virtual Lambdab16391e4FuncImpl* _Copy(void* where) = 0;
    virtual Lambdab16391e4FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdab16391e4FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdab16391e4FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14276cca0

// @f4 0x14276cd00
namespace f4m_14276cd00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14274c400(void*);

void FUN_14276cd00(Object* apArg1)
{
    FUN_14274c400(&apArg1->m8);
}
}   // namespace f4m_14276cd00

// @f4 0x14276cd10
namespace f4m_14276cd10 {
class NiRefObject {
public:
    bool FUN_14276cd10();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::FUN_14276cd10()
{
    return reference == 0;
}
}   // namespace f4m_14276cd10

// @f4 0x14276cd20
namespace f4m_14276cd20 {
// Returns the object it is given.
void* FUN_14276cd20(void* object)
{
    return object;
}
}   // namespace f4m_14276cd20

// @f4 0x14276cd30
namespace f4m_14276cd30 {
void* FUN_14276cd30(void* self) {
    return self;
}
}   // namespace f4m_14276cd30

// @f4 0x14276cd40
namespace f4m_14276cd40 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14276cd40(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14276cd40

// @f4 0x14276cd50
namespace f4m_14276cd50 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307fbd8;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b16391e4ab5327cbdd6c720c787ed6c8>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_b16391e4_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_14307fbd8;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_14276cd50

// @f4 0x14276cdd0
namespace f4m_14276cdd0 {
// src: reasoned name

extern unsigned char DAT_1438becd0[];

void* FUN_14276cdd0()
{
    return DAT_1438becd0;
}
}   // namespace f4m_14276cdd0

// @f4 0x14276cde0
namespace f4m_14276cde0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_14276cde0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_14276cde0

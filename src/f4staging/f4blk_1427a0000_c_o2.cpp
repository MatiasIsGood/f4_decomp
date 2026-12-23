// src/f4staging/f4blk_1427a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1427ac010
namespace f4m_1427ac010 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143083538;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ba8546611bc871ec2a1ca3d14ab7b49a>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_ba854661_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_143083538;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_1427ac010

// @f4 0x1427ac090
namespace f4m_1427ac090 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_193429bc...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda193429bcFuncImpl
{
    virtual Lambda193429bcFuncImpl* _Copy(void* where) = 0;
    virtual Lambda193429bcFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda193429bcFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda193429bcFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1427ac090

// @f4 0x1427ac0f0
namespace f4m_1427ac0f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_42508bb0...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda42508bb0FuncImpl
{
    virtual Lambda42508bb0FuncImpl* _Copy(void* where) = 0;
    virtual Lambda42508bb0FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda42508bb0FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda42508bb0FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1427ac0f0

// @f4 0x1427ac150
namespace f4m_1427ac150 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ba854661...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaba854661FuncImpl
{
    virtual Lambdaba854661FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaba854661FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaba854661FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaba854661FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1427ac150

// @f4 0x1427ac1b0
namespace f4m_1427ac1b0 {
void FUN_14279cbd0(void*, void*);

void* FUN_1427ac1b0(void* apArg1, void* apArg2)
{
    FUN_14279cbd0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_1427ac1b0

// @f4 0x1427ac1d0
namespace f4m_1427ac1d0 {
void FUN_14279edf0(void*, void*);

void* FUN_1427ac1d0(void* apArg1, void* apArg2)
{
    FUN_14279edf0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_1427ac1d0

// @f4 0x1427ac1f0
namespace f4m_1427ac1f0 {
class PinnedArrayAllocator;
void FUN_1427993c0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_1427ac1f0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_1427ac1f0()
{
    FUN_1427993c0(allocator);
}
}   // namespace f4m_1427ac1f0

// @f4 0x1427ac200
namespace f4m_1427ac200 {
struct Holder;

Holder* FUN_1427ac200(Holder* self)
{
    return self;
}
}   // namespace f4m_1427ac200

// @f4 0x1427ac210
namespace f4m_1427ac210 {
// FUN_1427ac210: hands its argument back unchanged.
void* FUN_1427ac210(void* self)
{
    return self;
}
}   // namespace f4m_1427ac210

// @f4 0x1427ac220
namespace f4m_1427ac220 {
void* FUN_1427ac220(void* self) {
    return self;
}
}   // namespace f4m_1427ac220

// @f4 0x1427ac230
namespace f4m_1427ac230 {
void* FUN_1427ac230(void* self) {
    return self;
}
}   // namespace f4m_1427ac230

// @f4 0x1427ac240
namespace f4m_1427ac240 {
// FUN_1427ac240: hands its argument back unchanged.
void* FUN_1427ac240(void* self)
{
    return self;
}
}   // namespace f4m_1427ac240

// @f4 0x1427ac250
namespace f4m_1427ac250 {
void* FUN_1427ac250(void* self) {
    return self;
}
}   // namespace f4m_1427ac250

// @f4 0x1427ac260
namespace f4m_1427ac260 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1427ac260(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427ac260

// @f4 0x1427ac270
namespace f4m_1427ac270 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1427ac270(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427ac270

// @f4 0x1427ac280
namespace f4m_1427ac280 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1427ac280(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427ac280

// @f4 0x1427ac290
namespace f4m_1427ac290 {
class NiPointer {
public:
    bool FUN_1427ac290();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_1427ac290()
{
    return pointer == this;
}
}   // namespace f4m_1427ac290

// @f4 0x1427ac2a0
namespace f4m_1427ac2a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_1430834f8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_193429bc9a476f2b0613b82566cacb70>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_193429bc_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_1430834f8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1427ac2a0

// @f4 0x1427ac320
namespace f4m_1427ac320 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143083578;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_42508bb0ea655875a10b84da51e7510d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_42508bb0_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_143083578;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1427ac320

// @f4 0x1427ac3a0
namespace f4m_1427ac3a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143083538;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ba8546611bc871ec2a1ca3d14ab7b49a>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_ba854661_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_143083538;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_1427ac3a0

// @f4 0x1427ac430
namespace f4m_1427ac430 {
// src: reasoned name

extern unsigned char DAT_1438c31c0[];

void* FUN_1427ac430()
{
    return DAT_1438c31c0;
}
}   // namespace f4m_1427ac430

// @f4 0x1427ac440
namespace f4m_1427ac440 {
// src: reasoned name

extern unsigned char DAT_1438c3240[];

void* FUN_1427ac440()
{
    return DAT_1438c3240;
}
}   // namespace f4m_1427ac440

// @f4 0x1427ac450
namespace f4m_1427ac450 {
// src: reasoned name

extern unsigned char DAT_1438c3200[];

void* FUN_1427ac450()
{
    return DAT_1438c3200;
}
}   // namespace f4m_1427ac450

// @f4 0x1427ac460
namespace f4m_1427ac460 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1427ac460(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1427ac460

// @f4 0x1427ac490
namespace f4m_1427ac490 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1427ac490(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1427ac490

// @f4 0x1427ac4e0
namespace f4m_1427ac4e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1427ac4e0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1427ac4e0

// @f4 0x1427ac530
namespace f4m_1427ac530 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1427ac530(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1427ac530

// @f4 0x1427ac600
namespace f4m_1427ac600 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_1427ac600(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_1427ac600

// @f4 0x1427ac650
namespace f4m_1427ac650 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_1427ac650(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_1427ac650

// @f4 0x1427ac6a0
namespace f4m_1427ac6a0 {
struct MemoryManager;
struct Heap;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
Heap* FUN_141b0e470(MemoryManager* manager);
void FUN_141b14580(Heap* heap, void* allocation);

struct HeapAllocator
{
    void FUN_1427ac6a0(void* allocation);
};

void HeapAllocator::FUN_1427ac6a0(void* allocation)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Heap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b14580(heap, allocation);
}
}   // namespace f4m_1427ac6a0

// @f4 0x1427ac7e0
namespace f4m_1427ac7e0 {
class BSFixedString {
public:
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);
    void* data;
};

struct CachedString_FUN_141b41ca0 {
    CachedString_FUN_141b41ca0();
    BSFixedString str;
};

union QwordDword {
    QwordDword() { q = 0; d = 0; }
    void* q;
    uint32_t d;
};

struct Part_FUN_142793f90 {
    Part_FUN_142793f90();
    void* field00;
    void* field08;
};

struct Part_FUN_14278a040 {
    Part_FUN_14278a040();
    void* field00;
    void* field08;
};

struct Part_FUN_141b10d00 {
    Part_FUN_141b10d00();
    void* field00;
};

extern BSFixedString DAT_14671ec28;

class Record_FUN_1427ac7e0 {
public:
    Record_FUN_1427ac7e0();
    CachedString_FUN_141b41ca0 name00;
    CachedString_FUN_141b41ca0 name08;
    CachedString_FUN_141b41ca0 name10;
    QwordDword field18;
    Part_FUN_142793f90 part20;
    uint8_t flag30;
    uint8_t flag31;
    uint8_t flag32;
    uint8_t flag33;
    uint32_t field34;
    void* field38;
    CachedString_FUN_141b41ca0 name40;
    Part_FUN_14278a040 part48;
    BSFixedString text58;
    void* field60;
    void* field68;
    uint32_t field70;
    uint32_t field74;
    Part_FUN_141b10d00 part78;
};

Record_FUN_1427ac7e0::Record_FUN_1427ac7e0()
    : flag30(0), text58(DAT_14671ec28), field60(0), field68(0), field70(0)
{
}
}   // namespace f4m_1427ac7e0

// @f4 0x1427ac9f0
namespace f4m_1427ac9f0 {
struct Object;

class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct Member30_Object
{
	char data[0x18];
};

struct Member48_Object
{
	char data[0x18];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	BSFixedString k10;
	BSFixedString k18;
	BSFixedString k20;
	char pad28[0x8];
	Member30_Object k30;
	Member48_Object k48;
	BSFixedString k60;
	BSFixedString k68;
	char pad70[0x8];
	unsigned __int64 u78;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_1430835b8[];
extern void* DAT_14307b7c8[];
void FUN_141b0f450(void*, void*);
void FUN_14278a060(void*);
void FUN_1427940a0(void*);

void FUN_1427ac9f0(Object* apThis)
{
	unsigned __int64 v0 = apThis->u78;
	apThis->pVtable = DAT_1430835b8;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->k68.~BSFixedString();
	apThis->k60.~BSFixedString();
	FUN_14278a060(&apThis->k48);
	FUN_1427940a0(&apThis->k30);
	apThis->k20.~BSFixedString();
	apThis->k18.~BSFixedString();
	apThis->k10.~BSFixedString();
	apThis->pVtable = DAT_14307b7c8;
}
}   // namespace f4m_1427ac9f0

// @f4 0x1427acaa0
namespace f4m_1427acaa0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_1427acaa0(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1427acaa0

// @f4 0x1427acab0
namespace f4m_1427acab0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_1427acab0(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_1427acab0

// @f4 0x1427acac0
namespace f4m_1427acac0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* FUN_1427acac0(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_1427acac0

// @f4 0x1427acad0
namespace f4m_1427acad0 {
// An eight-byte value returned through memory.
struct Value_1427acad0
{
    Value_1427acad0(const Value_1427acad0& other) : value(other.value) {}

    uint64_t value;
};

struct Object_1427acad0
{
    Value_1427acad0 FUN_1427acad0() const;

    uint8_t unk00[0x28];
    Value_1427acad0 value; // 0x28
};

// Returns a copy of the value.
Value_1427acad0 Object_1427acad0::FUN_1427acad0() const
{
    return value;
}
}   // namespace f4m_1427acad0

// @f4 0x1427acaf0
namespace f4m_1427acaf0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    unsigned short unk38;
};

unsigned short FUN_1427acaf0(C* self)
{
    return self->unk38;
}
}   // namespace f4m_1427acaf0

// @f4 0x1427acb00
namespace f4m_1427acb00 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_14270de00(void*);

void FUN_1427acb00(Object* apArg1)
{
    FUN_14270de00(&apArg1->m30);
}
}   // namespace f4m_1427acb00

// @f4 0x1427acb10
namespace f4m_1427acb10 {
class Object_1427acb10 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual int32_t Base();  // slot 5
    char pad08[0x30];
    uint16_t first;  // 38
    uint16_t last;   // 3A
};

// Slot 5 plus the span last - first.
int32_t FUN_1427acb10(Object_1427acb10* object)
{
    int32_t span = object->last - object->first;
    return object->Base() + span;
}
}   // namespace f4m_1427acb10

// @f4 0x1427acb40
namespace f4m_1427acb40 {
namespace BSScript {
namespace Internal {
class ScriptFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsNative(const ScriptFunction*)
{
    return false;
}
}
}
}   // namespace f4m_1427acb40

// @f4 0x1427acb50
namespace f4m_1427acb50 {
struct UnkObject {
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
    uint16_t unk58;
    uint8_t unk5A;
};

unsigned int FUN_1427acb50(UnkObject* self) {
    return self->unk5A;
}
}   // namespace f4m_1427acb50

// @f4 0x1427acb60
namespace f4m_1427acb60 {
struct Object_1427acb60
{
    bool FUN_1427acb60() const;

    uint8_t unk00[0x48];
    uint32_t value; // 0x48
};

// Compares the field with zero.
bool Object_1427acb60::FUN_1427acb60() const
{
    return value == 0;
}
}   // namespace f4m_1427acb60

// @f4 0x1427acb70
namespace f4m_1427acb70 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    unsigned short unk58;
};

unsigned short FUN_1427acb70(C* self)
{
    return self->unk58;
}
}   // namespace f4m_1427acb70

// @f4 0x1427acb80
namespace f4m_1427acb80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int unk40;
};

int FUN_1427acb80(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1427acb80

// @f4 0x1427acb90
namespace f4m_1427acb90 {
struct UnkObject {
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
    uint8_t unk60;
};

void* FUN_1427acb90(UnkObject* self) {
    return &self->unk60;
}
}   // namespace f4m_1427acb90

// @f4 0x1427acba0
namespace f4m_1427acba0 {
class BSFixedString {
public:
	BSFixedString() throw();
	~BSFixedString() throw();
	const char* data;
};

namespace BSScript {
class Stack;
class StackFrame;
namespace Internal {
class ScriptFunction;
}

struct TypeInfo {
	union {
		unsigned long long rawType;
		unsigned int type;
	};
	TypeInfo() { rawType = 0; type = 0; }
};

class Variable {
public:
	TypeInfo varType;
	unsigned long long value;
	explicit Variable(const TypeInfo& t) : varType(t), value(0) {}

private:
	friend class Internal::ScriptFunction;
	void Cleanup();
};

class StackFrame {
public:
	Stack* rkParent;
};

class Stack {
public:
	unsigned int GetPageForFrame(const StackFrame* frame) const;
	Variable& GetStackFrameVariable(const StackFrame* frame, unsigned int index, unsigned int page);
};

namespace Internal {
struct VDescEntry {
	BSFixedString name;
	TypeInfo type;
};

extern VDescEntry DAT_14671e6e8;
extern unsigned int DAT_14671e6f8;
extern void DAT_142c074e0();

class VDescTable {
public:
	VDescEntry* entries;
	unsigned short paramCount;
	unsigned short totalCount;

	const VDescEntry& Get(unsigned int i) const
	{
		if (i < totalCount)
			return entries[i];
		if (!(DAT_14671e6f8 & 1)) {
			DAT_14671e6f8 |= 1;
			new (&DAT_14671e6e8) VDescEntry();
			atexit(DAT_142c074e0);
		}
		return DAT_14671e6e8;
	}

};

class IFunction {
public:
	virtual ~IFunction();
	void* refCount;
};

class ScriptFunction : public IFunction {
public:
	BSFixedString sName;
	BSFixedString sObjName;
	BSFixedString sStateName;
	TypeInfo kRetType;
	VDescTable kDescTable;
	virtual void InsertLocals(StackFrame& arFrame) const;
};

// src: PC_PDB_2019 0x1427acba0
void ScriptFunction::InsertLocals(StackFrame& arFrame) const
{
	unsigned int page = arFrame.rkParent->GetPageForFrame(&arFrame);
	for (unsigned int i = kDescTable.paramCount; i < kDescTable.totalCount; ++i) {
		const VDescEntry& entry = kDescTable.Get(i);
		Variable local(entry.type);
		Variable& slot = arFrame.rkParent->GetStackFrameVariable(&arFrame, i, page);
		TypeInfo t = local.varType;
		local.varType = slot.varType;
		slot.varType = t;
		unsigned long long v = local.value;
		local.value = slot.value;
		slot.value = v;
		local.Cleanup();
	}
}
}
}
}   // namespace f4m_1427acba0

// @f4 0x1427accb0
namespace f4m_1427accb0 {
struct Object
{
    uint8_t unknown000[0x58];
    uint32_t count;
};

extern "C" bool FUN_14273e700(void* context, Object* inner);

int FUN_1427accb0(void* object, Object* const& source, void* data, void* context, bool flag)
{
    Object* inner = source;
    if (inner != nullptr && inner->count > 0)
    {
        if (flag)
            return 1;
        return FUN_14273e700(context, inner) ? 2 : 3;
    }
    return 4;
}
}   // namespace f4m_1427accb0

// @f4 0x1427acd00
namespace f4m_1427acd00 {
// Stand-in for the object whose member at +0x68 is handed out by address.
struct OwnerAt68 {
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    void* unk10;    // +0x10
    void* unk18;    // +0x18
    void* unk20;    // +0x20
    void* unk28;    // +0x28
    void* unk30;    // +0x30
    void* unk38;    // +0x38
    void* unk40;    // +0x40
    void* unk48;    // +0x48
    void* unk50;    // +0x50
    void* unk58;    // +0x58
    void* unk60;    // +0x60
    uint8_t mem68;  // +0x68
};

void* FUN_1427acd00(OwnerAt68* self)
{
    return &self->mem68;
}
}   // namespace f4m_1427acd00

// @f4 0x1427acd10
namespace f4m_1427acd10 {
namespace BSScript
{
    namespace ByteCode
    {
        class PackedInstructionStream
        {
        public:
            int GetInstructionNumberForOffset(uint32_t auiOffset) const;

            uint32_t uiSize;            // 0x00
            uint32_t pad04;
            void* pData;                // 0x08
        };
    }

    class IFunction
    {
    public:
        virtual ~IFunction();
        virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
        virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
        virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16();
        virtual bool TranslateIPToLineNumber(unsigned int auiIP, unsigned int& aruiLineNumber) const = 0;   // slot 17

        volatile long uiRefCount;       // 0x08
    };

    namespace Internal
    {
        class ScriptFunction : public IFunction
        {
        public:
            virtual bool TranslateIPToLineNumber(unsigned int auiIP, unsigned int& aruiLineNumber) const;

            char pad10[0x48 - 0x10];
            ByteCode::PackedInstructionStream kInstructions;    // 0x48
            char pad58[0x70 - 0x58];
            unsigned int uiLineNumberCount;                     // 0x70
            unsigned short* pLineNumbersA;                      // 0x78
        };
    }
}


// src: PC_PDB_2019 0x1427acd10
bool BSScript::Internal::ScriptFunction::TranslateIPToLineNumber(unsigned int auiIP, unsigned int& aruiLineNumber) const
{
    bool bResult = pLineNumbersA && uiLineNumberCount;
    if (bResult)
    {
        unsigned int uiLast = uiLineNumberCount - 1;
        unsigned int uiInstruction = kInstructions.GetInstructionNumberForOffset(auiIP);
        aruiLineNumber = pLineNumbersA[uiInstruction < uiLast ? uiInstruction : uiLast];
    }
    else
    {
        aruiLineNumber = 0;
    }
    return bResult;
}
}   // namespace f4m_1427acd10

// @f4 0x1427ace70
namespace f4m_1427ace70 {
namespace BSScript {
namespace Internal {
class ScriptFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool CanBeCalledFromTasklets(const ScriptFunction*)
{
    return true;
}
}
}
}   // namespace f4m_1427ace70

// @f4 0x1427ace80
namespace f4m_1427ace80 {
namespace BSScript {
namespace Internal {
class ScriptFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
void SetCallableFromTasklets(ScriptFunction*, bool)
{
}
}
}
}   // namespace f4m_1427ace80

// @f4 0x1427ace90
namespace f4m_1427ace90 {
void* FUN_1427ace90(void** self) { *self = NULL; return self; }
}   // namespace f4m_1427ace90

// @f4 0x1427acea0
namespace f4m_1427acea0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* initializationState);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

struct ScriptFunction
{
    ScriptFunction* FUN_1427acea0(uint32_t destructionFlags);
};

void FUN_1427ac9f0(ScriptFunction* function);

ScriptFunction* ScriptFunction::FUN_1427acea0(uint32_t destructionFlags)
{
    FUN_1427ac9f0(this);
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427acea0

// @f4 0x1427acf10
namespace f4m_1427acf10 {
extern float DAT_1438c4178;
extern uint8_t DAT_1438c4188;
extern float DAT_1438c41e8;
extern void* DAT_1458d0aa8;
extern unsigned char DAT_14671ec50[];

void* FUN_1427ad730(void*);
void FUN_1427b6750();
void FUN_142809e70(uint32_t);

void FUN_1427acf10()
{
    FUN_142809e70(DAT_1438c4188);
    DAT_1438c4178 = DAT_1438c41e8;
    FUN_1427b6750();
    if (DAT_1458d0aa8 == 0) {
        DAT_1458d0aa8 = FUN_1427ad730(DAT_14671ec50);
    }
}
}   // namespace f4m_1427acf10

// @f4 0x1427acf60
namespace f4m_1427acf60 {
extern void* DAT_1458d0aa8;
void FUN_1427adbf0(void*);
void FUN_1427b08d0();
void FUN_1427b67f0();

void FUN_1427acf60()
{
    FUN_1427b08d0();
    if (DAT_1458d0aa8 != 0)
    {
        FUN_1427adbf0(DAT_1458d0aa8);
        DAT_1458d0aa8 = 0;
    }
    FUN_1427b67f0();
}
}   // namespace f4m_1427acf60

// @f4 0x1427acfa0
namespace f4m_1427acfa0 {
struct Object_1427acfa0 {
    uint32_t kind;  // 00
    void* data;     // 08
};

// Initializes to kind 0 with no data.
Object_1427acfa0* FUN_1427acfa0(Object_1427acfa0* object)
{
    object->kind = 0;
    object->data = 0;
    return object;
}
}   // namespace f4m_1427acfa0

// @f4 0x1427acfc0
namespace f4m_1427acfc0 {
struct Object_1427acfc0 {
    uint32_t kind;  // 00
    void* data;     // 08
};

// Initializes to kind 0 with the given data.
Object_1427acfc0* FUN_1427acfc0(Object_1427acfc0* object, void* data)
{
    object->kind = 0;
    object->data = data;
    return object;
}
}   // namespace f4m_1427acfc0

// @f4 0x1427acfe0
namespace f4m_1427acfe0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct Object_1427acfe0 {
    char pad00[8];
    void* block;  // 08
};

// Frees the block at +8 on the engine heap and clears it.
void FUN_1427acfe0(Object_1427acfe0* object)
{
    if (object->block) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object->block, true);
        object->block = 0;
    }
}
}   // namespace f4m_1427acfe0

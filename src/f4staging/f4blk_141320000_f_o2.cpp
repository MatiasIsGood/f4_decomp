// src/f4staging/f4blk_141320000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14132f060
namespace f4m_14132f060 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d901e8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_3786e9703307cff26b8fe5f52b4734d0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_3786e970_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d901e8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14132f060

// @f4 0x14132f0f0
namespace f4m_14132f0f0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d902e8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ce7b2ef8_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d902e8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14132f0f0

// @f4 0x14132f170
namespace f4m_14132f170 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90268;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_fde5815b1f49c19cc09e8cd360ecf410>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_fde5815b_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90268;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14132f170

// @f4 0x14132f200
namespace f4m_14132f200 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142d90228[];
void FUN_141b0f450(void*, void*);
void* FUN_141b0e470(void*);
void* FUN_141b13f70(void*, int, int);

struct Scratch {
    volatile int value;
};

void* FUN_14132f200(void* src, void* mem)
{
    Scratch scratch;
    scratch.value = 0;
    if (mem == nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* heap = FUN_141b0e470(DAT_1438cc980);
        mem = FUN_141b13f70(heap, 0x40, 8);
    }
    if (mem != nullptr)
    {
        ((void**)mem)[0] = (void*)DAT_142d90228;
        ((void**)mem)[1] = ((void**)src)[1];
        ((void**)mem)[2] = ((void**)src)[2];
        ((void**)mem)[3] = ((void**)src)[3];
        ((void**)mem)[4] = ((void**)src)[4];
        ((void**)mem)[5] = ((void**)src)[5];
    }
    return mem;
}
}   // namespace f4m_14132f200

// @f4 0x14132f2a0
namespace f4m_14132f2a0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0bc23d5b...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda0bc23d5bFuncImpl
{
    virtual Lambda0bc23d5bFuncImpl* _Copy(void* where) = 0;
    virtual Lambda0bc23d5bFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0bc23d5bFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda0bc23d5bFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14132f2a0

// @f4 0x14132f300
namespace f4m_14132f300 {
// FUN_14132f300: std::function implementation slot 4 (delete this) for a callable stored with the
// thread scrap allocator: destroys the callable, then frees its block to the scrap heap when
// a_deallocate is set.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

struct ScrapHeap;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
ScrapHeap* FUN_141b0e470(InstancePool* a_pool);
void FUN_141b14580(ScrapHeap* a_heap, void* a_block);

class ScrapFunctionImpl
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void FUN_14132f300(bool a_deallocate);
    virtual void Destroy(bool a_deallocate);
};

void ScrapFunctionImpl::FUN_14132f300(bool a_deallocate)
{
    Destroy(false);
    if (a_deallocate) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), this);
    }
}
}   // namespace f4m_14132f300

// @f4 0x14132f360
namespace f4m_14132f360 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ce7b2ef8...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdace7b2ef8FuncImpl
{
    virtual Lambdace7b2ef8FuncImpl* _Copy(void* where) = 0;
    virtual Lambdace7b2ef8FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdace7b2ef8FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdace7b2ef8FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14132f360

// @f4 0x14132f3c0
namespace f4m_14132f3c0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_fde5815b...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdafde5815bFuncImpl
{
    virtual Lambdafde5815bFuncImpl* _Copy(void* where) = 0;
    virtual Lambdafde5815bFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdafde5815bFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdafde5815bFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14132f3c0

// @f4 0x14132f420
namespace f4m_14132f420 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ffd3f523...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaffd3f523FuncImpl
{
    virtual Lambdaffd3f523FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaffd3f523FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaffd3f523FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaffd3f523FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14132f420

// @f4 0x14132f480
namespace f4m_14132f480 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14132a090(void*);

void FUN_14132f480(Object* apArg1)
{
    FUN_14132a090(&apArg1->m8);
}
}   // namespace f4m_14132f480

// @f4 0x14132f490
namespace f4m_14132f490 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141329c30(void*);

void FUN_14132f490(Object* apArg1)
{
    FUN_141329c30(&apArg1->m8);
}
}   // namespace f4m_14132f490

// @f4 0x14132f4a0
namespace f4m_14132f4a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14132a1c0(void*);

void FUN_14132f4a0(Object* apArg1)
{
    FUN_14132a1c0(&apArg1->m8);
}
}   // namespace f4m_14132f4a0

// @f4 0x14132f4b0
namespace f4m_14132f4b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141329f30(void*);

void FUN_14132f4b0(Object* apArg1)
{
    FUN_141329f30(&apArg1->m8);
}
}   // namespace f4m_14132f4b0

// @f4 0x14132f4c0
namespace f4m_14132f4c0 {
void FUN_141329d60(char*, void*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_14132f4c0(char* p0, void* p1)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x28));
    FUN_141329d60((p0 + 0x8), p1, v1);
}
}   // namespace f4m_14132f4c0

// @f4 0x14132f4d0
namespace f4m_14132f4d0 {
void* FUN_14132f4d0(void* value)
{
    return value;
}
}   // namespace f4m_14132f4d0

// @f4 0x14132f4e0
namespace f4m_14132f4e0 {
void* FUN_14132f4e0(void* value)
{
    return value;
}
}   // namespace f4m_14132f4e0

// @f4 0x14132f4f0
namespace f4m_14132f4f0 {
void* FUN_14132f4f0(void* value)
{
    return value;
}
}   // namespace f4m_14132f4f0

// @f4 0x14132f500
namespace f4m_14132f500 {
void* FUN_14132f500(void* value)
{
    return value;
}
}   // namespace f4m_14132f500

// @f4 0x14132f510
namespace f4m_14132f510 {
void* FUN_14132f510(void* value)
{
    return value;
}
}   // namespace f4m_14132f510

// @f4 0x14132f520
namespace f4m_14132f520 {
void* FUN_14132f520(void* value)
{
    return value;
}
}   // namespace f4m_14132f520

// @f4 0x14132f530
namespace f4m_14132f530 {
void* FUN_14132f530(void* value)
{
    return value;
}
}   // namespace f4m_14132f530

// @f4 0x14132f540
namespace f4m_14132f540 {
void* FUN_14132f540(void* value)
{
    return value;
}
}   // namespace f4m_14132f540

// @f4 0x14132f550
namespace f4m_14132f550 {
void* FUN_14132f550(void* value)
{
    return value;
}
}   // namespace f4m_14132f550

// @f4 0x14132f560
namespace f4m_14132f560 {
void* FUN_14132f560(void* value)
{
    return value;
}
}   // namespace f4m_14132f560

// @f4 0x14132f570
namespace f4m_14132f570 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14132f570(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14132f570

// @f4 0x14132f580
namespace f4m_14132f580 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14132f580(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14132f580

// @f4 0x14132f590
namespace f4m_14132f590 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14132f590(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14132f590

// @f4 0x14132f5a0
namespace f4m_14132f5a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14132f5a0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14132f5a0

// @f4 0x14132f5b0
namespace f4m_14132f5b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14132f5b0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14132f5b0

// @f4 0x14132f5c0
namespace f4m_14132f5c0 {
void* FUN_14132f5c0(void* value)
{
    return value;
}
}   // namespace f4m_14132f5c0

// @f4 0x14132f5d0
namespace f4m_14132f5d0 {
void* FUN_14132f5d0(void* value)
{
    return value;
}
}   // namespace f4m_14132f5d0

// @f4 0x14132f5e0
namespace f4m_14132f5e0 {
void* FUN_14132f5e0(void* value)
{
    return value;
}
}   // namespace f4m_14132f5e0

// @f4 0x14132f5f0
namespace f4m_14132f5f0 {
void* FUN_14132f5f0(void* value)
{
    return value;
}
}   // namespace f4m_14132f5f0

// @f4 0x14132f600
namespace f4m_14132f600 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d902a8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_0bc23d5b7c7de87ef94325d843ed86e3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_0bc23d5b_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d902a8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14132f600

// @f4 0x14132f690
namespace f4m_14132f690 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d901e8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_3786e9703307cff26b8fe5f52b4734d0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_3786e970_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d901e8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14132f690

// @f4 0x14132f720
namespace f4m_14132f720 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d902e8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ce7b2ef8_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d902e8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14132f720

// @f4 0x14132f7a0
namespace f4m_14132f7a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90268;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_fde5815b1f49c19cc09e8cd360ecf410>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_fde5815b_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90268;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14132f7a0

// @f4 0x14132f830
namespace f4m_14132f830 {
extern const void* const DAT_142d90228;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

extern "C" void FUN_141b0f450(void* pool, int* initState);
extern "C" void* FUN_141b0e470(void* pool);
extern "C" void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

struct ThreadScrapSTLAllocator_32f830 {
    ThreadScrapSTLAllocator_32f830() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

struct InventoryEventCallbackImpl {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator_32f830 allocator;
    uint8_t pad50[8];
};

// src: PC_PDB_2019 0x14132f830
InventoryEventCallbackImpl* FUN_14132f830(InventoryEventCallbackImpl* impl, void* _Where)
{
    ThreadScrapSTLAllocator_32f830 allocator;
    InventoryEventCallbackImpl* copy = static_cast<InventoryEventCallbackImpl*>(_Where);
    if (!copy) {
        copy = static_cast<InventoryEventCallbackImpl*>(allocator.allocate(sizeof(InventoryEventCallbackImpl)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90228;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace f4m_14132f830

// @f4 0x14132f8d0
namespace f4m_14132f8d0 {
// src: reasoned name

extern unsigned char DAT_14380e750[];

void* FUN_14132f8d0()
{
    return DAT_14380e750;
}
}   // namespace f4m_14132f8d0

// @f4 0x14132f8e0
namespace f4m_14132f8e0 {
// src: reasoned name

extern unsigned char DAT_14380e630[];

void* FUN_14132f8e0()
{
    return DAT_14380e630;
}
}   // namespace f4m_14132f8e0

// @f4 0x14132f8f0
namespace f4m_14132f8f0 {
// src: reasoned name

extern unsigned char DAT_14380e790[];

void* FUN_14132f8f0()
{
    return DAT_14380e790;
}
}   // namespace f4m_14132f8f0

// @f4 0x14132f900
namespace f4m_14132f900 {
// src: reasoned name

extern unsigned char DAT_14380e710[];

void* FUN_14132f900()
{
    return DAT_14380e710;
}
}   // namespace f4m_14132f900

// @f4 0x14132f910
namespace f4m_14132f910 {
// src: reasoned name

extern unsigned char DAT_14380e670[];

void* FUN_14132f910()
{
    return DAT_14380e670;
}
}   // namespace f4m_14132f910

// @f4 0x14132f920
namespace f4m_14132f920 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_14132f920(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_14132f920

// @f4 0x14132f970
namespace f4m_14132f970 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_14132f970(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_14132f970

// @f4 0x14132f9c0
namespace f4m_14132f9c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_14132f9c0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_14132f9c0

// @f4 0x14132fa10
namespace f4m_14132fa10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_14132fa10(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_14132fa10

// @f4 0x14132fa60
namespace f4m_14132fa60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_14132fa60(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_14132fa60

// @f4 0x14132fab0
namespace f4m_14132fab0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_14132fab0(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_14132fab0

// @f4 0x14132fb00
namespace f4m_14132fb00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_14132fb00(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_14132fb00

// @f4 0x14132fb50
namespace f4m_14132fb50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_14132fb50(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_14132fb50

// @f4 0x14132fba0
namespace f4m_14132fba0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_14132fba0(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_14132fba0

// @f4 0x14132fbf0
namespace f4m_14132fbf0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_14132fbf0(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_14132fbf0

// @f4 0x14132fd00
namespace f4m_14132fd00 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14132fd00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14132fd00

// @f4 0x14132fd50
namespace f4m_14132fd50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14132fd50(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14132fd50

// @f4 0x14132fda0
namespace f4m_14132fda0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator {
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase {
    BSTArrayBase_FUN_141b10d00() throw();
};

// The handler's lock, created unlocked.
struct HandlerLock_14132fda0 : BSSpinLock {
    HandlerLock_14132fda0() throw() { owningThread = 0; lockCount = 0; }
};

struct EventArray : BSTArrayHeapAllocator_FUN_141b10fd0, BSTArrayBase_FUN_141b10d00 {};

class RefObject {
public:
    virtual ~RefObject() throw();
    long references;
};

struct EventSource {
    char prefix[0xb0];
    RefObject* object;
};
extern EventSource* DAT_1458d3308;

// Intrusive smart pointer to a RefObject.
struct RefObjectPtr_14132fda0 {
    RefObjectPtr_14132fda0() throw() : object(0) {}

    RefObjectPtr_14132fda0& operator=(RefObject* other)
    {
        RefObject* previous = object;
        if (other != previous) {
            if (other)
                _InterlockedIncrement(&other->references);
            object = other;
            if (previous && _InterlockedDecrement(&previous->references) == 0)
                delete previous;
        }
        return *this;
    }

    RefObject* object;
};

namespace GameScript {

class LOSEventHandler; // src: RTTI

class __declspec(novtable) EventSink {
public:
    virtual ~EventSink() throw();
};

template<class T>
struct SingletonRegistration {
    SingletonRegistration(T*& target) throw() { target = static_cast<T*>(this); }
    char unused;
};

extern LOSEventHandler* DAT_1459da228;

class LOSEventHandler : public EventSink, public SingletonRegistration<LOSEventHandler> {
public:
    LOSEventHandler() throw();
    virtual ~LOSEventHandler() throw();

private:
    RefObjectPtr_14132fda0 source;
    HandlerLock_14132fda0 lock;
    EventArray events;
};

LOSEventHandler::LOSEventHandler() throw()
    : SingletonRegistration<LOSEventHandler>(DAT_1459da228)
{
    source = DAT_1458d3308->object;
}

}
}   // namespace f4m_14132fda0

// @f4 0x14132fe50
namespace f4m_14132fe50 {
void FUN_141334a40(char*);
extern char DAT_142d90448[];
extern char* DAT_1459da228;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14132fe50(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x20) - 0x20)) = DAT_142d90448;
    FUN_141334a40((arg0 + 0x20));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value2 != 0) {
        long value3 = _InterlockedDecrement(reinterpret_cast<long*>((value2 + 0x8)));
        if (value3 == 0) {
            char* value4 = *reinterpret_cast<char**>(value2);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value2))[0](value2, 1);
        }
    }
    DAT_1459da228 = 0;
}
}   // namespace f4m_14132fe50

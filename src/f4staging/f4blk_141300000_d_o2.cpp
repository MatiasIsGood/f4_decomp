// src/f4staging/f4blk_141300000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x14130d050
namespace f4m_14130d050 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<SingleSimpleArgument<...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d8f3d8[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript SingleSimpleArgument<...>: the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct SingleSimpleArgumentCallable_14130d050 {
    uint32_t field00;
    uint8_t unknown04[0x4];
    uint64_t field08;
    SingleSimpleArgumentCallable_14130d050(const SingleSimpleArgumentCallable_14130d050& other)
        : field00(other.field00), field08(other.field08) {}
};

// The stored function object for this callable.
struct SingleSimpleArgumentFunctionImpl_14130d050 {
    const void* vtable;
    SingleSimpleArgumentCallable_14130d050 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit SingleSimpleArgumentFunctionImpl_14130d050(const SingleSimpleArgumentCallable_14130d050& source) : vtable(DAT_142d8f3d8), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* ThreadScrapFunction_SingleSimpleArgument_Construct_14130d050(ScriptArrayCallbackFunction* function, const SingleSimpleArgumentCallable_14130d050& source)
{
    ThreadScrapSTLAllocator allocator;
    SingleSimpleArgumentCallable_14130d050 callable(source);
    void* block = allocator.allocate(sizeof(SingleSimpleArgumentFunctionImpl_14130d050));
    function->impl = block ? new (block) SingleSimpleArgumentFunctionImpl_14130d050(callable) : 0;
    return function;
}
}   // namespace f4m_14130d050

// @f4 0x14130d100
namespace f4m_14130d100 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_142d8f198[];

__int64 FUN_1412c5980(__int64, __int64);
void FUN_141b0f450(void*, void*);
void* FUN_141b0e470(void*);
void* FUN_141b13f70(void*, int, int);

struct ZeroSlot {
    volatile int value;
};

struct FunctorTemp {
    __int64 q[2];
};

struct FunctionStorage {
    __int64 q[4];
};

struct ReturnedFunction {
    __int64 p0;
    __int64 p8;
    __int64 p10;
    __int64 p18;
};

ReturnedFunction FUN_14130d100(FunctorTemp&& arFunctor)
{
    ReturnedFunction result;
    ZeroSlot zero;
    FunctorTemp tmp;
    FunctionStorage storage;

    zero.value = 0;

    __int64 tempAddr = FUN_1412c5980((__int64)&tmp, (__int64)&arFunctor);

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }

    void* heap = FUN_141b0e470(DAT_1438cc980);
    unsigned int size = 0x20;
    unsigned int alignment = size - 0x18;
    __int64 impl = (__int64)FUN_141b13f70(heap, (int)size, (int)alignment);

    if (impl != 0) {
        __int64 vtable = (__int64)DAT_142d8f198;
        __int64 dest = impl + 8;
        __int64 source = tempAddr;
        *(__int64*)impl = vtable;
        FUN_1412c5980(dest, source);
    } else {
        impl = 0;
    }

    __int64 held = *(__int64*)tempAddr;
    if (held != 0) {
        __int64 ref = held + 0x20;
        long count = _InterlockedDecrement((long*)(ref + 8));
        if ((count & 0x3ff) == 0) {
            __int64 vt = *(__int64*)ref;
            ((void (*)(__int64))(*(__int64*)(vt + 8)))(ref);
        }
    }

    if (impl == 0) {
        result.p18 = 0;
        return result;
    }

    if (impl == (__int64)&storage) {
        __int64 vt = *(__int64*)impl;
        __int64 dst = (__int64)&result;
        __int64 src = impl;
        __int64 moved = ((__int64 (*)(__int64, __int64))(*(__int64*)(vt + 8)))(src, dst);
        unsigned int arg2 = 0;
        __int64 arg1 = impl;
        result.p18 = moved;
        __int64 vt2 = *(__int64*)impl;
        ((void (*)(__int64, int))(*(__int64*)(vt2 + 0x20)))(arg1, (int)arg2);
        return result;
    }

    result.p18 = impl;
    return result;
}
}   // namespace f4m_14130d100

// @f4 0x14130d210
namespace f4m_14130d210 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_142d8f458[];

__int64 FUN_1412c5870(__int64, __int64);
void FUN_141b0f450(void*, void*);
void* FUN_141b0e470(void*);
void* FUN_141b13f70(void*, int, int);

struct ZeroSlot {
    volatile int value;
};

struct FunctorTemp {
    __int64 q[2];
};

struct FunctionStorage {
    __int64 q[4];
};

struct ReturnedFunction {
    __int64 p0;
    __int64 p8;
    __int64 p10;
    __int64 p18;
};

ReturnedFunction FUN_14130d210(FunctorTemp&& arFunctor)
{
    ReturnedFunction result;
    ZeroSlot zero;
    FunctorTemp tmp;
    FunctionStorage storage;

    zero.value = 0;

    __int64 tempAddr = FUN_1412c5870((__int64)&tmp, (__int64)&arFunctor);

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }

    void* heap = FUN_141b0e470(DAT_1438cc980);
    unsigned int size = 0x20;
    unsigned int alignment = size - 0x18;
    __int64 impl = (__int64)FUN_141b13f70(heap, (int)size, (int)alignment);

    if (impl != 0) {
        __int64 vtable = (__int64)DAT_142d8f458;
        __int64 dest = impl + 8;
        __int64 source = tempAddr;
        *(__int64*)impl = vtable;
        FUN_1412c5870(dest, source);
    } else {
        impl = 0;
    }

    __int64 held = *(__int64*)tempAddr;
    if (held != 0) {
        __int64 ref = held + 0x20;
        long count = _InterlockedDecrement((long*)(ref + 8));
        if ((count & 0x3ff) == 0) {
            __int64 vt = *(__int64*)ref;
            ((void (*)(__int64))(*(__int64*)(vt + 8)))(ref);
        }
    }

    if (impl == 0) {
        result.p18 = 0;
        return result;
    }

    if (impl == (__int64)&storage) {
        __int64 vt = *(__int64*)impl;
        __int64 dst = (__int64)&result;
        __int64 src = impl;
        __int64 moved = ((__int64 (*)(__int64, __int64))(*(__int64*)(vt + 8)))(src, dst);
        unsigned int arg2 = 0;
        __int64 arg1 = impl;
        result.p18 = moved;
        __int64 vt2 = *(__int64*)impl;
        ((void (*)(__int64, int))(*(__int64*)(vt2 + 0x20)))(arg1, (int)arg2);
        return result;
    }

    result.p18 = impl;
    return result;
}
}   // namespace f4m_14130d210

// @f4 0x14130d550
namespace f4m_14130d550 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f158;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_099db766 {
    explicit ScriptArrayCallbackImpl_099db766(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f158), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_099db76688b3e7d9a1ba0689b7c86b3f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_099db766_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_099db766));
    function->impl = new (block) ScriptArrayCallbackImpl_099db766(*lambda);
}
}   // namespace f4m_14130d550

// @f4 0x14130d6c0
namespace f4m_14130d6c0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f118;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_44d85ecd {
    explicit ScriptArrayCallbackImpl_44d85ecd(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f118), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_44d85ecd6175de7e9a3f9e6d25689f33>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_44d85ecd_ResetAlloc_14130d6c0(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_44d85ecd));
    function->impl = new (block) ScriptArrayCallbackImpl_44d85ecd(*lambda);
}
}   // namespace f4m_14130d6c0

// @f4 0x14130d760
namespace f4m_14130d760 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f2d8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_53c4cd4f {
    explicit ScriptArrayCallbackImpl_53c4cd4f(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f2d8), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_53c4cd4f_ResetAlloc_14130d760(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_53c4cd4f));
    function->impl = new (block) ScriptArrayCallbackImpl_53c4cd4f(*lambda);
}
}   // namespace f4m_14130d760

// @f4 0x14130d830
namespace f4m_14130d830 {
// src: RTTI. std::function<bool (BSScrapArray<BSScript::Variable>&)> taking a lambda (lambda_672a9e28...) with
// BSTThreadScrapSTLAllocator: VS2012 <functional> _Func_class::_Do_alloc, which allocates the
// _Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<Variable>&> from the
// thread scrap heap, constructs it from the lambda and stores it as the function's implementation.

extern const void* DAT_142d8f318;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

template <class T>
struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    template <class Other>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<Other>&) : state(0) {}
    ~BSTThreadScrapSTLAllocator() {}
    T* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return static_cast<T*>(FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * sizeof(T), 8));
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda672a9e28
{
    void* capture00;
    void* capture08;
};

struct Lambda672a9e28FuncImpl
{
    Lambda672a9e28FuncImpl(const Lambda672a9e28& func,
        const BSTThreadScrapSTLAllocator<Lambda672a9e28FuncImpl>& al = BSTThreadScrapSTLAllocator<Lambda672a9e28FuncImpl>())
        : vftable(&DAT_142d8f318), callee(func), allocator(al)
    {
    }

    const void* vftable;
    Lambda672a9e28 callee;
    BSTThreadScrapSTLAllocator<Lambda672a9e28FuncImpl> allocator;
};

struct ScrapVariableArrayFunction
{
    void _Do_alloc(const Lambda672a9e28& val, BSTThreadScrapSTLAllocator<void> ax);

    void* space[3];                  // small-object storage
    Lambda672a9e28FuncImpl* impl;    // 18
};

void ScrapVariableArrayFunction::_Do_alloc(const Lambda672a9e28& val, BSTThreadScrapSTLAllocator<void> ax)
{
    BSTThreadScrapSTLAllocator<Lambda672a9e28FuncImpl> al = ax;
    Lambda672a9e28FuncImpl* ptr = al.allocate(1);
    impl = ::new (ptr) Lambda672a9e28FuncImpl(val);
}
}   // namespace f4m_14130d830

// @f4 0x14130d8d0
namespace f4m_14130d8d0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f218;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_74a5677d {
    explicit ScriptArrayCallbackImpl_74a5677d(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f218), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_74a5677d8445429941d293114f04ff81>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_74a5677d_ResetAlloc_14130d8d0(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_74a5677d));
    function->impl = new (block) ScriptArrayCallbackImpl_74a5677d(*lambda);
}
}   // namespace f4m_14130d8d0

// @f4 0x14130d970
namespace f4m_14130d970 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f1d8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_79fdf6b8 {
    explicit ScriptArrayCallbackImpl_79fdf6b8(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f1d8), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_79fdf6b8350d099fe950940aa51b4afc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_79fdf6b8_ResetAlloc_14130d970(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_79fdf6b8));
    function->impl = new (block) ScriptArrayCallbackImpl_79fdf6b8(*lambda);
}
}   // namespace f4m_14130d970

// @f4 0x14130da70
namespace f4m_14130da70 {
extern const unsigned char DAT_142d8f298[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(void* cbuffer, unsigned* fence);
void* FUN_141b0e470(void* cbuffer);
void* FUN_141b13f70(void* heap, size_t bytes, size_t alignment);

// Callable layout allocated inside the function implementation.  // src: PDB 1.10.155
struct FuncImpl
{
    const void* vftable;
    void* event;
    void* owner;
    unsigned char reserved[8];
};

// Function object holding the implementation pointer at offset 0x18.  // src: PDB 1.10.155
struct FuncClass
{
    unsigned char reserved[0x18];
    FuncImpl* impl;
};

// Two captured pointers of the event-handler lambda.  // src: PDB 1.10.155
struct Callable
{
    void* event;
    void* owner;
};

// Stateless scrap allocator forwarded to the allocation hook.  // src: PDB 1.10.155
struct ThreadScrapAllocator
{
};

// Guard whose zeroed state must be published before the init check.
struct Guard
{
    volatile int state;
};

// Allocates the callable in a scrap block and installs it in the function object.  // src: PDB 1.10.155
void FUN_14130da70(FuncClass* self, Callable* value, ThreadScrapAllocator allocator)
{
    FuncClass* p = self;
    Guard guard;
    guard.state = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    void* heap = FUN_141b0e470(DAT_1438cc980);
    FuncImpl* impl = (FuncImpl*)FUN_141b13f70(heap, sizeof(FuncImpl), __alignof(FuncImpl));
    if (impl != nullptr)
    {
        impl->vftable = DAT_142d8f298;
        impl->event = value->event;
        impl->owner = value->owner;
        p->impl = impl;
    }
    else
        p->impl = nullptr;
}
}   // namespace f4m_14130da70

// @f4 0x14130dba0
namespace f4m_14130dba0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern const void* const DAT_142d8f198;

extern "C" void FUN_141b0f450(void* pool, int* initState);
extern "C" void* FUN_141b0e470(void* pool);
extern "C" void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);
extern "C" void FUN_1412c5980(void* obj, const void* src);

namespace BSScript {
struct Variable;
}

template <class T>
struct BSScrapArray;

namespace std {
template <class T>
struct BSTThreadScrapSTLAllocator {
    BSTThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};
}

namespace GameScript {
struct SingleActorArgument {
    void* pArg;
    void* rVM;
};
}

struct FuncStorage {
    void* pad[3];
    void* impl;
};

// src: PC_PDB_2019 0x14130dba0
void FUN_14130dba0(FuncStorage* function, GameScript::SingleActorArgument& _Val, std::BSTThreadScrapSTLAllocator<void> _Ax)
{
    std::BSTThreadScrapSTLAllocator<void> allocator;
    void* block = allocator.allocate(0x20);
    void* result;
    if (block) {
        result = block;
        *reinterpret_cast<const void**>(block) = &DAT_142d8f198;
        FUN_1412c5980(reinterpret_cast<uint8_t*>(block) + 8, &_Val);
    } else {
        result = 0;
    }
    function->impl = result;
}
}   // namespace f4m_14130dba0

// @f4 0x14130dce0
namespace f4m_14130dce0 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<TopicInfoEventArguments>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d8f498[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

struct ThreadScrapSTLAllocator_30dce0 {
    ThreadScrapSTLAllocator_30dce0() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

struct ThreadScrapAllocatorCopy_30dce0 {
};

struct RefCountedObject {
    uint8_t pad00[0x28];
    volatile long refCount;
};

struct EventArgumentPointer {
    RefCountedObject* object;
    EventArgumentPointer(const EventArgumentPointer& rhs)
    {
        object = rhs.object;
        RefCountedObject* ref = rhs.object;
        if (ref) {
            _InterlockedIncrement(&ref->refCount);
        }
        object = ref;
    }
};

struct TopicInfoEventArguments {
    EventArgumentPointer argument;
    uint8_t flag08;
    uint8_t pad09[7];
    void* field10;
    TopicInfoEventArguments(const TopicInfoEventArguments& other)
        : argument(other.argument), flag08(other.flag08), field10(other.field10) {}
};

struct TopicInfoEventArgumentsFunctionImpl {
    const void* vtable;
    TopicInfoEventArguments callable;
    ThreadScrapAllocatorCopy_30dce0 allocator;
    explicit TopicInfoEventArgumentsFunctionImpl(const TopicInfoEventArguments& source)
        : vtable(DAT_142d8f498), callable(source) {}
};

struct ScriptArrayCallbackFunction_30dce0 {
    void* storage[3];
    void* impl;
};

// src: PC_PDB_2019 0x14130dce0
void FUN_14130dce0(ScriptArrayCallbackFunction_30dce0* function, const TopicInfoEventArguments& source)
{
    ThreadScrapSTLAllocator_30dce0 allocator;
    void* block = allocator.allocate(sizeof(TopicInfoEventArgumentsFunctionImpl));
    function->impl = block ? new (block) TopicInfoEventArgumentsFunctionImpl(source) : 0;
}
}   // namespace f4m_14130dce0

// @f4 0x14130dd90
namespace f4m_14130dd90 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f158;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_099db766 {
    explicit ScriptArrayCallbackImpl_099db766(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f158), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_099db76688b3e7d9a1ba0689b7c86b3f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_099db766_ResetAlloc_14130dd90(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_099db766));
    function->impl = new (block) ScriptArrayCallbackImpl_099db766(*lambda);
}
}   // namespace f4m_14130dd90

// @f4 0x14130de60
namespace f4m_14130de60 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f258;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_443487bc {
    explicit ScriptArrayCallbackImpl_443487bc(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f258), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_443487bcb1670fdeccb22dd4dfbf70cd>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_443487bc_ResetAlloc_14130de60(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_443487bc));
    function->impl = new (block) ScriptArrayCallbackImpl_443487bc(*lambda);
}
}   // namespace f4m_14130de60

// @f4 0x14130df00
namespace f4m_14130df00 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f118;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_44d85ecd {
    explicit ScriptArrayCallbackImpl_44d85ecd(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f118), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_44d85ecd6175de7e9a3f9e6d25689f33>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_44d85ecd_ResetAlloc_14130df00(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_44d85ecd));
    function->impl = new (block) ScriptArrayCallbackImpl_44d85ecd(*lambda);
}
}   // namespace f4m_14130df00

// @f4 0x14130dfa0
namespace f4m_14130dfa0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f2d8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_53c4cd4f {
    explicit ScriptArrayCallbackImpl_53c4cd4f(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f2d8), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_53c4cd4f_ResetAlloc_14130dfa0(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_53c4cd4f));
    function->impl = new (block) ScriptArrayCallbackImpl_53c4cd4f(*lambda);
}
}   // namespace f4m_14130dfa0

// src/f4staging/f4blk_1412f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1412fd2e0
namespace f4m_1412fd2e0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8ed38;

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

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_898abd29 {
    explicit ScriptArrayCallbackImpl_898abd29(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d8ed38), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_898abd2961a84fe7b4220d0b27c32717>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_898abd29_ResetAlloc_1412fd2e0(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_898abd29));
    function->impl = new (block) ScriptArrayCallbackImpl_898abd29(*lambda);
}
}   // namespace f4m_1412fd2e0

// @f4 0x1412fd510
namespace f4m_1412fd510 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8ec78;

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

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_39ffcfa6 {
    explicit ScriptArrayCallbackImpl_39ffcfa6(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d8ec78), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_39ffcfa6da85b565c1035d777af94bf4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_39ffcfa6_ResetAlloc_1412fd510(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_39ffcfa6));
    function->impl = new (block) ScriptArrayCallbackImpl_39ffcfa6(*lambda);
}
}   // namespace f4m_1412fd510

// @f4 0x1412fd670
namespace f4m_1412fd670 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8ed38;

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

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_898abd29 {
    explicit ScriptArrayCallbackImpl_898abd29(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d8ed38), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_898abd2961a84fe7b4220d0b27c32717>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_898abd29_ResetAlloc_1412fd670(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_898abd29));
    function->impl = new (block) ScriptArrayCallbackImpl_898abd29(*lambda);
}
}   // namespace f4m_1412fd670

// @f4 0x1412fda10
namespace f4m_1412fda10 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1412fda10(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1412fda10

// @f4 0x1412fda30
namespace f4m_1412fda30 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1412fda30: construct the array allocator and base, then return it.
void* FUN_1412fda30(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412fda30

// @f4 0x1412fde60
namespace f4m_1412fde60 {
extern "C" void FUN_1426ed160(void* ptr);

struct RefCounted_1412fde60 {
    volatile long refCount;
};

struct Result_1412fde60 {
    void* ptr0;
    RefCounted_1412fde60* ptr8;
};

extern "C" Result_1412fde60* FUN_1412fde60(Result_1412fde60* self, void** src, RefCounted_1412fde60** src2)
{
    void* v = *src;
    self->ptr0 = v;
    void* v2 = *src;
    if (v2 != nullptr) {
        FUN_1426ed160(v2);
    }
    RefCounted_1412fde60* r = *src2;
    self->ptr8 = r;
    RefCounted_1412fde60* r2 = *src2;
    if (r2 != nullptr) {
        _InterlockedIncrement(&r2->refCount);
    }
    return self;
}
}   // namespace f4m_1412fde60

// @f4 0x1412fdeb0
namespace f4m_1412fdeb0 {
extern "C" void FUN_1426ed160(void* ptr);

struct RefCounted_1412fde60 {
    volatile long refCount;
};

struct Result_1412fde60 {
    void* ptr0;
    RefCounted_1412fde60* ptr8;
};

extern "C" Result_1412fde60* FUN_1412fdeb0(Result_1412fde60* self, void** src, RefCounted_1412fde60** src2)
{
    void* v = *src;
    self->ptr0 = v;
    void* v2 = *src;
    if (v2 != nullptr) {
        FUN_1426ed160(v2);
    }
    RefCounted_1412fde60* r = *src2;
    self->ptr8 = r;
    RefCounted_1412fde60* r2 = *src2;
    if (r2 != nullptr) {
        _InterlockedIncrement(&r2->refCount);
    }
    return self;
}
}   // namespace f4m_1412fdeb0

// @f4 0x1412fdf60
namespace f4m_1412fdf60 {
extern "C" void FUN_1426ed160(void* self);

struct FUN_1412fdf60_Result {
    void* unk00;
    void* unk08;
};

extern "C" FUN_1412fdf60_Result* FUN_1412fdf60(FUN_1412fdf60_Result* self, void* param_rdx, void** param_r8)
{
    void* value = *param_r8;
    self->unk00 = value;
    if (*param_r8 != nullptr) {
        FUN_1426ed160(*param_r8);
        self->unk08 = param_rdx;
    } else {
        self->unk08 = param_rdx;
    }
    return self;
}
}   // namespace f4m_1412fdf60

// @f4 0x1412fdfb0
namespace f4m_1412fdfb0 {
void FUN_1426ed160(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_1412fdfb0(char* arg0, char* arg1, char* arg2, char* arg3)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg2);
    if (value2 != 0) {
        FUN_1426ed160(value2);
    }
    char* value5 = *reinterpret_cast<char**>(arg3);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value5;
    char* value6 = *reinterpret_cast<char**>(arg3);
    if (value6 != 0) {
        long value7 = _InterlockedIncrement(reinterpret_cast<long*>(value6));
    }
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    return arg0;
}
}   // namespace f4m_1412fdfb0

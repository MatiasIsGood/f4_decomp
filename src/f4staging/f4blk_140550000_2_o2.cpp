// src/f4staging/f4blk_140550000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x140552030
namespace f4m_140552030 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_9ef11ac1...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142ca2608;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda9ef11ac1
{
};

struct Lambda9ef11ac1FuncImpl
{
    template <class Other>
    Lambda9ef11ac1FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca2608), callee(func), allocator(al)
    {
    }
    Lambda9ef11ac1FuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda9ef11ac1 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda9ef11ac1FuncImpl* Lambda9ef11ac1FuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda9ef11ac1FuncImpl(callee);
    return static_cast<Lambda9ef11ac1FuncImpl*>(where);
}
}   // namespace f4m_140552030

// @f4 0x1405520a0
namespace f4m_1405520a0 {
// vtable of std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, BSContainer::ForEachResult,
// unsigned int, float> for this capture-less lambda
extern const void* const DAT_142ca27c8;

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

struct ForEachResultCallbackImpl {
    const void* vtable;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<...lambda..., BSTThreadScrapSTLAllocator<void>, BSContainer::ForEachResult, ...>::_Copy):
// copies the stored lambda into the given storage, or into a block from the thread's scrap heap
ForEachResultCallbackImpl* FUN_1405520a0(const ForEachResultCallbackImpl* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ForEachResultCallbackImpl* copy = static_cast<ForEachResultCallbackImpl*>(where);
    if (!copy) {
        copy = static_cast<ForEachResultCallbackImpl*>(allocator.allocate(sizeof(ForEachResultCallbackImpl)));
    }
    if (copy) {
        copy->vtable = &DAT_142ca27c8;
    }
    return copy;
}
}   // namespace f4m_1405520a0

// @f4 0x140552110
namespace f4m_140552110 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b0b33eca...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142ca25c8;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdab0b33eca
{
};

struct Lambdab0b33ecaFuncImpl
{
    template <class Other>
    Lambdab0b33ecaFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca25c8), callee(func), allocator(al)
    {
    }
    Lambdab0b33ecaFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambdab0b33eca callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdab0b33ecaFuncImpl* Lambdab0b33ecaFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdab0b33ecaFuncImpl(callee);
    return static_cast<Lambdab0b33ecaFuncImpl*>(where);
}
}   // namespace f4m_140552110

// @f4 0x140552180
namespace f4m_140552180 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142ca2488;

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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ba9be308207c335d9f716b9c88a731e2>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_ba9be308_Copy(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &DAT_142ca2488;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace f4m_140552180

// @f4 0x140552220
namespace f4m_140552220 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142ca2308;
extern void FUN_141b0f450(char* scratch, int* flag);
extern void* FUN_141b0efd0(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* FUN_140552220(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_140552220(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_142ca2308;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_140552220

// @f4 0x1405522a0
namespace f4m_1405522a0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_beab7441...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142ca2808;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdabeab7441
{
};

struct Lambdabeab7441FuncImpl
{
    template <class Other>
    Lambdabeab7441FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca2808), callee(func), allocator(al)
    {
    }
    Lambdabeab7441FuncImpl* _Copy(void* where);

    const void* vftable;
    Lambdabeab7441 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdabeab7441FuncImpl* Lambdabeab7441FuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdabeab7441FuncImpl(callee);
    return static_cast<Lambdabeab7441FuncImpl*>(where);
}
}   // namespace f4m_1405522a0

// @f4 0x140552310
namespace f4m_140552310 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142ca24c8;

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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_d628282d615ee146795c281527b66ba1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_d628282d_Copy(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &DAT_142ca24c8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace f4m_140552310

// @f4 0x1405523b0
namespace f4m_1405523b0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142ca2348;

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

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_de5fa4cfc080620cf719239da513c45b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_de5fa4cf_Copy(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &DAT_142ca2348;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace f4m_1405523b0

// @f4 0x140552440
namespace f4m_140552440 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142ca2508;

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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_e6a7dd0792c8290a0b473794b0ea4e78>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_e6a7dd07_Copy(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &DAT_142ca2508;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace f4m_140552440

// @f4 0x1405524e0
namespace f4m_1405524e0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_eea0087e...>, BSTThreadScrapSTLAllocator<void>,
// BSContainer::ForEachResult, unsigned int, float>, virtual slot 0: _Copy (VS2012 <functional>: clone into the
// given storage or a fresh thread scrap heap block).

extern const void* DAT_142ca2688;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct ForEachLambda
{
};

struct ForEachLambdaFuncImpl
{
    template <class Other>
    ForEachLambdaFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca2688), callee(func), allocator(al)
    {
    }
    ForEachLambdaFuncImpl* _Copy(void* where);

    const void* vftable;
    ForEachLambda callee;
    BSTThreadScrapSTLAllocator allocator;
};

ForEachLambdaFuncImpl* ForEachLambdaFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) ForEachLambdaFuncImpl(callee);
    return static_cast<ForEachLambdaFuncImpl*>(where);
}
}   // namespace f4m_1405524e0

// @f4 0x140552550
namespace f4m_140552550 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<SetPapyrusVarFunctor>, BSTThreadScrapSTLAllocator<void>,
// BSContainer::ForEachResult, BSScript::Object*>, virtual slot 0: _Copy (clone into the given storage or a
// thread scrap heap block).

extern const void* DAT_142ca23c8;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSFixedString;
void FUN_141b41d70(BSFixedString* self, const BSFixedString* rhs) throw();   // BSFixedString copy constructor

struct BSIntrusiveRefCounted
{
    void* vtable;
    volatile long refCount;
};

struct ObjectPtr
{
    ObjectPtr(const ObjectPtr& rhs) : ptr(rhs.ptr)
    {
        if (rhs.ptr)
            _InterlockedIncrement(&rhs.ptr->refCount);
    }
    BSIntrusiveRefCounted* ptr;
};

struct BSFixedString
{
    BSFixedString(const BSFixedString& rhs) { FUN_141b41d70(this, &rhs); }
    const char* data;
};

struct SetPapyrusVarFunctor
{
    ObjectPtr object;
    BSFixedString name;
    void* value;
};

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x28, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct SetPapyrusVarFunctorFuncImpl
{
    template <class Other>
    SetPapyrusVarFunctorFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca23c8), callee(func), allocator(al)
    {
    }
    SetPapyrusVarFunctorFuncImpl* _Copy(void* where);

    const void* vftable;
    SetPapyrusVarFunctor callee;
    BSTThreadScrapSTLAllocator allocator;
};

SetPapyrusVarFunctorFuncImpl* SetPapyrusVarFunctorFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) SetPapyrusVarFunctorFuncImpl(callee);
    return static_cast<SetPapyrusVarFunctorFuncImpl*>(where);
}
}   // namespace f4m_140552550

// @f4 0x140552630
namespace f4m_140552630 {
// src: RTTI. std::_Func_impl<std::_Callable_fun<bool (*)(BSScrapArray<BSScript::Variable>&)>,
// BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>, virtual slot 4: _Delete_this
// (VS2012 <functional>: destroy through the virtual destructor, then hand the block back to the thread scrap heap).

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

struct ScrapArrayFuncImpl
{
    virtual ScrapArrayFuncImpl* _Copy(void* where) = 0;
    virtual ScrapArrayFuncImpl* _Move(void* where) = 0;
    virtual bool _Do_call(void* array) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ScrapArrayFuncImpl() {}

    bool (*callee)(void* array);
    BSTThreadScrapSTLAllocator allocator;
};

void ScrapArrayFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140552630

// @f4 0x140552690
namespace f4m_140552690 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_13e98d26...>, BSTThreadScrapSTLAllocator<void>,
// BSContainer::ForEachResult, unsigned int, float>, virtual slot 4: _Delete_this (VS2012 <functional>: destroy
// through the virtual destructor, then hand the block back to the thread scrap heap).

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

struct ForEachUIntFloatLambdaFuncImpl
{
    virtual ForEachUIntFloatLambdaFuncImpl* _Copy(void* where) = 0;
    virtual ForEachUIntFloatLambdaFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ForEachUIntFloatLambdaFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void ForEachUIntFloatLambdaFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140552690

// @f4 0x1405526f0
namespace f4m_1405526f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_2d6b8ee0...>, BSTThreadScrapSTLAllocator<void>,
// BSContainer::ForEachResult, BSScript::Object*>, virtual slot 4: _Delete_this (VS2012 <functional>: destroy
// through the virtual destructor, then hand the block back to the thread scrap heap).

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

struct ForEachObjectLambda2d6bFuncImpl
{
    virtual ForEachObjectLambda2d6bFuncImpl* _Copy(void* where) = 0;
    virtual ForEachObjectLambda2d6bFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ForEachObjectLambda2d6bFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void ForEachObjectLambda2d6bFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1405526f0

// @f4 0x140552750
namespace f4m_140552750 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_3265f8f8...>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>, virtual slot 4: _Delete_this (VS2012 <functional>: destroy
// through the virtual destructor, then hand the block back to the thread scrap heap).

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

struct ScrapArrayLambda3265FuncImpl
{
    virtual ScrapArrayLambda3265FuncImpl* _Copy(void* where) = 0;
    virtual ScrapArrayLambda3265FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ScrapArrayLambda3265FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void ScrapArrayLambda3265FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140552750

// @f4 0x1405527b0
namespace f4m_1405527b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_37beb9fc...>, BSTThreadScrapSTLAllocator<void>,
// BSContainer::ForEachResult, unsigned int, float>, virtual slot 4: _Delete_this (VS2012 <functional>: destroy
// through the virtual destructor, then hand the block back to the thread scrap heap).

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

struct ForEachUIntFloatLambda37beFuncImpl
{
    virtual ForEachUIntFloatLambda37beFuncImpl* _Copy(void* where) = 0;
    virtual ForEachUIntFloatLambda37beFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ForEachUIntFloatLambda37beFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void ForEachUIntFloatLambda37beFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1405527b0

// @f4 0x140552810
namespace f4m_140552810 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_48efb91e...>, BSTThreadScrapSTLAllocator<void>,
// BSContainer::ForEachResult, unsigned int, float>, virtual slot 4: _Delete_this (VS2012 <functional>: destroy
// through the virtual destructor, then hand the block back to the thread scrap heap).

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

struct ForEachUIntFloatLambda48efFuncImpl
{
    virtual ForEachUIntFloatLambda48efFuncImpl* _Copy(void* where) = 0;
    virtual ForEachUIntFloatLambda48efFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ForEachUIntFloatLambda48efFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void ForEachUIntFloatLambda48efFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140552810

// @f4 0x140552870
namespace f4m_140552870 {
struct MemoryManager;
struct ThreadScrapHeap;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
ThreadScrapHeap* FUN_141b0e470(MemoryManager* manager);
void FUN_141b14580(ThreadScrapHeap* heap, void* storage);

struct ScriptVisitor
{
    typedef void (*DestroyCallback)(ScriptVisitor*, uint32_t);
    static const size_t destroySlot = 5;
    const DestroyCallback* dispatch;

    void FUN_140552870(bool releaseStorage);
};

void ScriptVisitor::FUN_140552870(bool releaseStorage)
{
    dispatch[destroySlot](this, 0);
    if (releaseStorage)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ThreadScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
        FUN_141b14580(heap, this);
    }
}
}   // namespace f4m_140552870

// @f4 0x1405528d0
namespace f4m_1405528d0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_541a261e...>, std::allocator<std::function<void
// (Interface3D::Renderer*)>>, void, Interface3D::Renderer*>, virtual slot 4: _Delete_this (VS2012 <functional>:
// destroy through the virtual destructor, then free the block through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

struct RendererLambda541aFuncImpl
{
    virtual RendererLambda541aFuncImpl* _Copy(void* where) = 0;
    virtual RendererLambda541aFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(void* renderer) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RendererLambda541aFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void RendererLambda541aFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1405528d0

// @f4 0x140552930
namespace f4m_140552930 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_8011a55e...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda8011a55eFuncImpl
{
    virtual Lambda8011a55eFuncImpl* _Copy(void* where) = 0;
    virtual Lambda8011a55eFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda8011a55eFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda8011a55eFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140552930

// @f4 0x140552990
namespace f4m_140552990 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_80b87164...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda80b87164FuncImpl
{
    virtual Lambda80b87164FuncImpl* _Copy(void* where) = 0;
    virtual Lambda80b87164FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda80b87164FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda80b87164FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140552990

// @f4 0x1405529f0
namespace f4m_1405529f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_8698aa50...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda8698aa50FuncImpl
{
    virtual Lambda8698aa50FuncImpl* _Copy(void* where) = 0;
    virtual Lambda8698aa50FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda8698aa50FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda8698aa50FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1405529f0

// @f4 0x140552a50
namespace f4m_140552a50 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_9ef11ac1...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda9ef11ac1FuncImpl
{
    virtual Lambda9ef11ac1FuncImpl* _Copy(void* where) = 0;
    virtual Lambda9ef11ac1FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda9ef11ac1FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda9ef11ac1FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140552a50

// @f4 0x140552ab0
namespace f4m_140552ab0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a268fc89...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaa268fc89FuncImpl
{
    virtual Lambdaa268fc89FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa268fc89FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa268fc89FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaa268fc89FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140552ab0

// @f4 0x140552b10
namespace f4m_140552b10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b0b33eca...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdab0b33ecaFuncImpl
{
    virtual Lambdab0b33ecaFuncImpl* _Copy(void* where) = 0;
    virtual Lambdab0b33ecaFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdab0b33ecaFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdab0b33ecaFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140552b10

// @f4 0x140552b70
namespace f4m_140552b70 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ba9be308...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaba9be308FuncImpl
{
    virtual Lambdaba9be308FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaba9be308FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaba9be308FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaba9be308FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140552b70

// @f4 0x140552bd0
namespace f4m_140552bd0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_bddc1f6b...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

struct Lambdabddc1f6bFuncImpl
{
    virtual Lambdabddc1f6bFuncImpl* _Copy(void* where) = 0;
    virtual Lambdabddc1f6bFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdabddc1f6bFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdabddc1f6bFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140552bd0

// @f4 0x140552c30
namespace f4m_140552c30 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_beab7441...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdabeab7441FuncImpl
{
    virtual Lambdabeab7441FuncImpl* _Copy(void* where) = 0;
    virtual Lambdabeab7441FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdabeab7441FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdabeab7441FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140552c30

// @f4 0x140552c90
namespace f4m_140552c90 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d628282d...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdad628282dFuncImpl
{
    virtual Lambdad628282dFuncImpl* _Copy(void* where) = 0;
    virtual Lambdad628282dFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdad628282dFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdad628282dFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140552c90

// @f4 0x140552cf0
namespace f4m_140552cf0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_de5fa4cf...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdade5fa4cfFuncImpl
{
    virtual Lambdade5fa4cfFuncImpl* _Copy(void* where) = 0;
    virtual Lambdade5fa4cfFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdade5fa4cfFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdade5fa4cfFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140552cf0

// @f4 0x140552d50
namespace f4m_140552d50 {
struct ManagedObject
{
    virtual ~ManagedObject();
    virtual void Update();
    virtual void Load();
    virtual void Save();
    virtual void Reset();
    virtual void Destroy(uint32_t flags);
};

struct MemoryManager;
struct ObjectHeap;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
ObjectHeap* FUN_141b0e470(MemoryManager* manager);
void FUN_141b14580(ObjectHeap* heap, ManagedObject* object);

void FUN_140552d50(ManagedObject* object, bool releaseMemory)
{
    object->Destroy(0);
    if (releaseMemory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), object);
    }
}
}   // namespace f4m_140552d50

// @f4 0x140552db0
namespace f4m_140552db0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_eea0087e...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaeea0087eFuncImpl
{
    virtual Lambdaeea0087eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaeea0087eFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaeea0087eFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaeea0087eFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140552db0

// @f4 0x140552e10
namespace f4m_140552e10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<SetPapyrusVarFunctor>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct SetPapyrusVarFunctorFuncImpl
{
    virtual SetPapyrusVarFunctorFuncImpl* _Copy(void* where) = 0;
    virtual SetPapyrusVarFunctorFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~SetPapyrusVarFunctorFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void SetPapyrusVarFunctorFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140552e10

// @f4 0x140552e70
namespace f4m_140552e70 {
// std::_Func_impl wrapping a plain function pointer.  src: RTTI (class key)
// The stored callable is a function pointer at offset 8, after the vtable pointer.
namespace BSScript {
class Variable;
}
template <class T>
class BSScrapArray;

class FuncImpl {
public:
    virtual bool FUN_140552e70(BSScrapArray<BSScript::Variable>& arg);

    bool (*fn)(BSScrapArray<BSScript::Variable>&);
};

// Forwards the argument to the stored function pointer in tail position.
bool FuncImpl::FUN_140552e70(BSScrapArray<BSScript::Variable>& arg)
{
    return fn(arg);
}
}   // namespace f4m_140552e70

// @f4 0x140552e80
namespace f4m_140552e80 {
// console log the timer dump prints to
extern void* DAT_1458e0ae0;
// "\tGame-time timer %u expires in %.2f hours"
extern const char DAT_142ca21a0[];
// formatted print to the console log
void FUN_141262e90(void* log, const char* format, ...);

// src: STRING "\tGame-time timer %u expires in %.2f hours": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintGameTimeTimer_140552e80(const void* context, const uint32_t& timerID, const float& remaining)
{
    FUN_141262e90(DAT_1458e0ae0, DAT_142ca21a0, timerID, remaining);
    return 1;
}
}   // namespace f4m_140552e80

// @f4 0x140552ec0
namespace f4m_140552ec0 {
void FUN_140537530(void*, void*);

void FUN_140552ec0(void* rcx, void* rdx)
{
    rdx = *(void**)rdx;
    rcx = (void*)((uintptr_t)rcx + 8);
    FUN_140537530(rcx, rdx);
}
}   // namespace f4m_140552ec0

// @f4 0x140552f20
namespace f4m_140552f20 {
// console log the timer dump prints to
extern void* DAT_1458e0ae0;
// "\tReal-time timer %u expires in %.2f seconds"
extern const char DAT_142ca2170[];
// formatted print to the console log
void FUN_141262e90(void* log, const char* format, ...);

// src: STRING "\tReal-time timer %u expires in %.2f seconds": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintRealTimeTimer_140552f20(const void* context, const uint32_t& timerID, const float& remaining)
{
    FUN_141262e90(DAT_1458e0ae0, DAT_142ca2170, timerID, remaining);
    return 1;
}
}   // namespace f4m_140552f20

// @f4 0x140552f60
namespace f4m_140552f60 {
// console log the timer dump prints to
extern void* DAT_1458e0ae0;
// "\tGame-time timer %u expires in %.2f hours"
extern const char DAT_142ca21a0[];
// formatted print to the console log
void FUN_141262e90(void* log, const char* format, ...);

// src: STRING "\tGame-time timer %u expires in %.2f hours": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintGameTimeTimer_140552f60(const void* context, const uint32_t& timerID, const float& remaining)
{
    FUN_141262e90(DAT_1458e0ae0, DAT_142ca21a0, timerID, remaining);
    return 1;
}
}   // namespace f4m_140552f60

// @f4 0x140552fa0
namespace f4m_140552fa0 {
void FUN_140537b20(void*, void*);

void FUN_140552fa0(void* rcx, void* rdx)
{
    rdx = *(void**)rdx;
    rcx = (void*)((uintptr_t)rcx + 8);
    FUN_140537b20(rcx, rdx);
}
}   // namespace f4m_140552fa0

// @f4 0x140552fb0
namespace f4m_140552fb0 {
class SubObject
{
public:
    const char* FUN_141b41fe0();
};

struct Node
{
    unsigned char unknown000[0x4c];
    uint8_t enabled;
    unsigned char unknown04D[0x1bb];
    SubObject unknown208;
};

extern char DAT_142c4bb83[];
extern void* DAT_1458e0ae0;

void FUN_141262e90(void* logger, const char* format, const char* name, const char* status);

void FUN_140552fb0(void* context, Node* const& object)
{
    Node* node = object;
    SubObject* sub = &node->unknown208;
    uint8_t enabled = node->enabled;
    const char* name = sub->FUN_141b41fe0();
    FUN_141262e90(DAT_1458e0ae0, "   %s %s", name, enabled ? ": ENABLED" : DAT_142c4bb83);
}
}   // namespace f4m_140552fb0

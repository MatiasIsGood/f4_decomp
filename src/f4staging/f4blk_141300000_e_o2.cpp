// src/f4staging/f4blk_141300000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14130e070
namespace f4m_14130e070 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f318;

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
struct ScriptArrayCallbackImpl_672a9e28 {
    explicit ScriptArrayCallbackImpl_672a9e28(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f318), capture0(lambda.capture0), capture1(lambda.capture1) {}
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

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_672a9e28d3924c6c989b92853963f20f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_672a9e28_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_672a9e28));
    function->impl = new (block) ScriptArrayCallbackImpl_672a9e28(*lambda);
}
}   // namespace f4m_14130e070

// @f4 0x14130e110
namespace f4m_14130e110 {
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
void ThreadScrapFunction_74a5677d_ResetAlloc_14130e110(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_74a5677d));
    function->impl = new (block) ScriptArrayCallbackImpl_74a5677d(*lambda);
}
}   // namespace f4m_14130e110

// @f4 0x14130e1b0
namespace f4m_14130e1b0 {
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
void ThreadScrapFunction_79fdf6b8_ResetAlloc_14130e1b0(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_79fdf6b8));
    function->impl = new (block) ScriptArrayCallbackImpl_79fdf6b8(*lambda);
}
}   // namespace f4m_14130e1b0

// @f4 0x14130e2b0
namespace f4m_14130e2b0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f298;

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
struct ScriptArrayCallbackImpl_eaa26a7c {
    explicit ScriptArrayCallbackImpl_eaa26a7c(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d8f298), capture0(lambda.capture0), capture1(lambda.capture1) {}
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

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_eaa26a7c_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_eaa26a7c));
    function->impl = new (block) ScriptArrayCallbackImpl_eaa26a7c(*lambda);
}
}   // namespace f4m_14130e2b0

// @f4 0x14130e3e0
namespace f4m_14130e3e0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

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
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> & __ptr64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<GameScript::SingleAc in the 2019 PC symbols; placeholder name kept (template: std::_Func_class<bool,BSScrapArray<BSScript::Variable> & __ptr64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::)
void FUN_14130e3e0(FuncStorage* function, GameScript::SingleActorArgument& _Val, std::BSTThreadScrapSTLAllocator<void> _Ax)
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
}   // namespace f4m_14130e3e0

// @f4 0x14130e480
namespace f4m_14130e480 {
class ScrapHeap {
public:
    void* Allocate(size_t, size_t) throw();
};

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap() throw();
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
// MemoryManager::UpdateInitState  // src: PC_PDB_2019 (name)
void FUN_141b0f450(void*, void*) throw();
// The vtable of the callable block this reset allocates.  src: reasoned (.rdata)
extern void* DAT_142d8f458[];

namespace BSScript {
    class Variable {};
}

template <typename T>
class BSScrapArray {};

template <typename T>
class BSTThreadScrapSTLAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    BSTThreadScrapSTLAllocator() throw() {}
    template <typename U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    T* allocate(size_t n) throw() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        ScrapHeap* heap = DAT_1438cc980.GetThreadScrapHeap();
        return (T*)heap->Allocate(n * sizeof(T), 8);
    }
    void deallocate(T* p, size_t) throw() {}

    void construct(T* p, const T& val) throw() {
        new ((void*)p) T(val);
    }
    void destroy(T* p) throw() {
        p->~T();
    }

    template <typename U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
    bool operator==(const BSTThreadScrapSTLAllocator&) const throw() { return true; }
    bool operator!=(const BSTThreadScrapSTLAllocator&) const throw() { return false; }
};

template <>
class BSTThreadScrapSTLAllocator<void> {
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;

    BSTThreadScrapSTLAllocator() throw() {}
    template <typename U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    template <typename U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
};

namespace GameScript {
    class SingleObjectRefrHandleArgument {
    public:
        void* pArg;
        void* rVM;
        SingleObjectRefrHandleArgument(const SingleObjectRefrHandleArgument& other) throw();
        bool operator()(BSScrapArray<BSScript::Variable>&) {
            return false;
        }
    };
}

// The callable block a std::function stores for this functor: its vtable and the copied argument.
// src: PC_PDB_2019 (layout from the constructor)
struct FuncImpl_14130e480 {
    void** vptr;
    GameScript::SingleObjectRefrHandleArgument arg;
    uint8_t pad18[8];

    FuncImpl_14130e480(const GameScript::SingleObjectRefrHandleArgument& a) : vptr(DAT_142d8f458), arg(a) {}
};

struct Scratch {
    volatile int value;
};

// src: PC_PDB_2019 0x14130e480
void FUN_14130e480(void* self, GameScript::SingleObjectRefrHandleArgument& val, BSTThreadScrapSTLAllocator<void> alloc)
{
    Scratch scratch;
    scratch.value = 0;
    BSTThreadScrapSTLAllocator<FuncImpl_14130e480> al(alloc);
    FuncImpl_14130e480* mem = al.allocate(1);
    FuncImpl_14130e480** pSlot = reinterpret_cast<FuncImpl_14130e480**>(static_cast<char*>(self) + 0x18);
    if (mem) {
        new (reinterpret_cast<void*>(mem)) FuncImpl_14130e480(val);
        *pSlot = mem;
    } else {
        *pSlot = 0;
    }
}
}   // namespace f4m_14130e480

// @f4 0x14130ea60
namespace f4m_14130ea60 {
struct InitializedOwner14130ea60 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner14130ea60* FUN_14130ea60(InitializedOwner14130ea60* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_14130ea60

// @f4 0x14130ea90
namespace f4m_14130ea90 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_14130ea90(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14130ea90

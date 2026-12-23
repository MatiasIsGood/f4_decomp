// src/f4staging/f4blk_141300000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <functional>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14130c090
namespace f4m_14130c090 {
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
struct SingleSimpleArgumentCallable_14130c090 {
    uint32_t field00;
    uint8_t unknown04[0x4];
    uint64_t field08;
    SingleSimpleArgumentCallable_14130c090(const SingleSimpleArgumentCallable_14130c090& other)
        : field00(other.field00), field08(other.field08) {}
};

// The stored function object for this callable.
struct SingleSimpleArgumentFunctionImpl_14130c090 {
    const void* vtable;
    SingleSimpleArgumentCallable_14130c090 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit SingleSimpleArgumentFunctionImpl_14130c090(const SingleSimpleArgumentCallable_14130c090& source) : vtable(DAT_142d8f3d8), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* ThreadScrapFunction_SingleSimpleArgument_Construct_14130c090(ScriptArrayCallbackFunction* function, const SingleSimpleArgumentCallable_14130c090& source)
{
    ThreadScrapSTLAllocator allocator;
    SingleSimpleArgumentCallable_14130c090 callable(source);
    void* block = allocator.allocate(sizeof(SingleSimpleArgumentFunctionImpl_14130c090));
    function->impl = block ? new (block) SingleSimpleArgumentFunctionImpl_14130c090(callable) : 0;
    return function;
}
}   // namespace f4m_14130c090

// @f4 0x14130c1f0
namespace f4m_14130c1f0 {
void FUN_14130d100(void* apThis);

void* FUN_14130c1f0(void* apThis)
{
	FUN_14130d100(apThis);
	return apThis;
}
}   // namespace f4m_14130c1f0

// @f4 0x14130c210
namespace f4m_14130c210 {
void FUN_1412c5980(void* apThis);

void* FUN_14130c210(void* apThis)
{
	FUN_1412c5980(apThis);
	return apThis;
}
}   // namespace f4m_14130c210

// @f4 0x14130c230
namespace f4m_14130c230 {
class ScrapHeap;

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap() throw();
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*) throw();
void* FUN_141b13f70(ScrapHeap*, uint32_t, uint32_t) throw();
void FUN_1412c5980(void*, const void*) throw();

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
        return (T*)FUN_141b13f70(heap, (uint32_t)(n * sizeof(T)), 8);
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
    struct Inner {
        void** vtbl;
        long refCount;
    };

    struct RefObj {
        uint8_t pad[0x20];
        Inner inner;
    };

    class SingleActorArgument {
    public:
        RefObj* obj;
        uint64_t unk08;
        SingleActorArgument(const SingleActorArgument& other) throw() {
            FUN_1412c5980(this, &other);
        }
        ~SingleActorArgument() throw() {
            if (obj) {
                Inner* inner = &obj->inner;
                if (((_InterlockedExchangeAdd(&inner->refCount, -1) - 1) & 0x3ff) == 0) {
                    ((void(*)(Inner*))inner->vtbl[1])(inner);
                }
            }
        }
        bool operator()(BSScrapArray<BSScript::Variable>&) const {
            return false;
        }
    };
}

struct FuncLayout {
    uint8_t pad0[0x18];
    void* impl;
};

struct Scratch {
    volatile int value;
};

typedef std::_Func_impl<
    std::_Callable_obj<GameScript::SingleActorArgument, false>,
    BSTThreadScrapSTLAllocator<void>,
    bool,
    BSScrapArray<BSScript::Variable>&,
    std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil
> ImplType;

FuncLayout* FUN_14130c230(FuncLayout* dst, std::allocator_arg_t, const BSTThreadScrapSTLAllocator<void>& alloc, GameScript::SingleActorArgument arg)
{
    Scratch scratch;
    scratch.value = 0;
    BSTThreadScrapSTLAllocator<ImplType> al(alloc);
    ImplType* mem = al.allocate(1);
    dst->impl = new ((void*)mem) ImplType(arg, alloc);
    return dst;
}
}   // namespace f4m_14130c230

// @f4 0x14130c2f0
namespace f4m_14130c2f0 {
void FUN_14130d210(void* apThis);

void* FUN_14130c2f0(void* apThis)
{
	FUN_14130d210(apThis);
	return apThis;
}
}   // namespace f4m_14130c2f0

// @f4 0x14130c310
namespace f4m_14130c310 {
void FUN_1412c5870(void* apThis);

void* FUN_14130c310(void* apThis)
{
	FUN_1412c5870(apThis);
	return apThis;
}
}   // namespace f4m_14130c310

// @f4 0x14130c330
namespace f4m_14130c330 {
class ScrapHeap {
public:
    void* Allocate(size_t, size_t) throw();
};

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap() throw();
};

extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState  // src: PC_PDB_2019 (name)
void FUN_141b0f450(void*, void*) throw();
extern MemoryManager DAT_1438cc980;
// The vtable of the callable block this constructor allocates.  src: reasoned (.rdata)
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
    struct Inner {
        void** vtbl;
        long refCount;
    };

    struct RefObj {
        uint8_t pad[0x20];
        Inner inner;
    };

    class SingleObjectRefrHandleArgument {
    public:
        RefObj* obj;
        uint64_t unk08;
        SingleObjectRefrHandleArgument(const SingleObjectRefrHandleArgument& other) throw();
        ~SingleObjectRefrHandleArgument() throw() {
            if (obj) {
                Inner* inner = &obj->inner;
                if (((_InterlockedExchangeAdd(&inner->refCount, -1) - 1) & 0x3ff) == 0) {
                    ((void(*)(Inner*))inner->vtbl[1])(inner);
                }
            }
        }
        bool operator()(BSScrapArray<BSScript::Variable>&) const {
            return false;
        }
    };
}

// The callable block a std::function allocates for this functor: its vtable and the copied argument.
// src: PC_PDB_2019 (layout from the constructor)
struct FuncImpl_14130c330 {
    void** vptr;
    GameScript::SingleObjectRefrHandleArgument arg;
    uint8_t pad18[8];

    FuncImpl_14130c330(const GameScript::SingleObjectRefrHandleArgument& a) : vptr(DAT_142d8f458), arg(a) {}
};

struct FuncLayout {
    uint8_t pad0[0x18];
    void* impl;
};

struct Scratch {
    volatile int value;
};

// src: PC_PDB_2019 0x14130c330
FuncLayout* FUN_14130c330(FuncLayout* dst, void* apArgTag, const BSTThreadScrapSTLAllocator<void>& alloc, GameScript::SingleObjectRefrHandleArgument arg)
{
    Scratch scratch;
    scratch.value = 0;
    BSTThreadScrapSTLAllocator<FuncImpl_14130c330> al(alloc);
    FuncImpl_14130c330* mem = al.allocate(1);
    dst->impl = new ((void*)mem) FuncImpl_14130c330(arg);
    return dst;
}
}   // namespace f4m_14130c330

// @f4 0x14130c3f0
namespace f4m_14130c3f0 {
void FUN_14130d320(void* apThis);

void* FUN_14130c3f0(void* apThis)
{
	FUN_14130d320(apThis);
	return apThis;
}
}   // namespace f4m_14130c3f0

// @f4 0x14130c440
namespace f4m_14130c440 {
// Allocates the callable stored in a std::function.  // src: PDB 1.10.155 — std::_Func_class::_Do_alloc
extern "C" void FUN_14130dce0(void* self, void* functor, char* scratch);

// Reference-counted handle base embedded in script objects.  // src: PDB 1.10.155
struct BSHandleRefObject
{
    virtual void slot0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// Script speaker reference with its handle base at offset 0x20.  // src: PDB 1.10.155
struct SpeakerObject
{
    unsigned char pad0[0x20];
    BSHandleRefObject handleRef;
};

// Functor passed to the std::function constructor.  // src: PDB 1.10.155 — TopicInfoEventArguments
struct TopicInfoEventArguments
{
    SpeakerObject* spSpeaker;
};

struct FunctionBase
{
};

// std::function constructor for topic-info event arguments.  // src: PDB 1.10.155
FunctionBase* FUN_14130c440(FunctionBase* self, int allocatorTag, void* allocator, TopicInfoEventArguments* args)
{
    char scratch;
    FUN_14130dce0(self, args, &scratch);
    SpeakerObject* speaker = args->spSpeaker;
    if (speaker != nullptr)
        speaker->handleRef.DecRefHandle();
    return self;
}
}   // namespace f4m_14130c440

// @f4 0x14130c590
namespace f4m_14130c590 {
struct Variable;

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern uint32_t DAT_1467347b4;

struct AllocationContextScope_14130c930
{
    int32_t previous;   

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

struct Variable_14130c930
{
    uint64_t unk00;   
    uint64_t unk08;   
};

struct Object_14130c930;
void* FUN_141b10d00(BSTArrayBase*);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b114b0(void* allocator);
bool FUN_141308fb0(const void* source, Object_14130c930* destination);
bool FUN_141308ed0(const void* source, Object_14130c930* destination);
bool FUN_140551440(Object_14130c930* array, uint32_t count);
void FUN_1426f0fb0(Variable_14130c930* destination, const Variable_14130c930& source);
void FUN_1426f0960(Variable*);

struct Object_14130c930
{
    void* allocator;
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Construct()
    {
        allocator = 0;
        heap.data = 0;
        heap.capacity = 0;
        FUN_141b10d00(&base);
    }

    void Destroy()
    {
        if (heap.data)
        {
            Variable_14130c930* variable = static_cast<Variable_14130c930*>(heap.data);
            uint32_t count = base.size;
            for (uint32_t index = 0; index < count; ++index)
            {
                FUN_1426f0960(reinterpret_cast<Variable*>(variable));
                ++variable;
            }
            FUN_141b114b0(this);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};


// src: PC_PDB_2019 0x14130c590
bool FUN_14130c590(const void* infoSource, const void* argSource, Object_14130c930* arArgs)
{
    AllocationContextScope_14130c930 scope;
    scope.Enter(0x12);

    Object_14130c930 infoArgs;
    infoArgs.Construct();

    bool succeeded = FUN_141308fb0(infoSource, &infoArgs);
    if (succeeded)
    {
        Object_14130c930 fragmentArgs;
        fragmentArgs.Construct();

        succeeded = FUN_141308ed0(argSource, &fragmentArgs);
        if (succeeded)
        {
            uint32_t infoCount = (&infoArgs.base.size)[0];
            uint32_t fragmentCount = fragmentArgs.base.size;
            FUN_140551440(arArgs, fragmentCount + infoCount);

            for (uint32_t index = 0; index < infoArgs.base.size; ++index)
                FUN_1426f0fb0(&static_cast<Variable_14130c930*>(arArgs->heap.data)[index], static_cast<Variable_14130c930*>(infoArgs.heap.data)[index]);

            for (uint32_t index = 0; index < fragmentCount; ++index)
                FUN_1426f0fb0(&static_cast<Variable_14130c930*>(arArgs->heap.data)[infoCount + index], (const Variable_14130c930&)static_cast<Variable_14130c930*>(fragmentArgs.heap.data)[index]);
        }
        fragmentArgs.Destroy();
    }
    infoArgs.Destroy();

    scope.Leave();
    return succeeded;
}
}   // namespace f4m_14130c590

// @f4 0x14130c760
namespace f4m_14130c760 {
struct Variable;

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern uint32_t DAT_1467347b4;

struct AllocationContextScope_14130c930
{
    int32_t previous;   

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

struct Variable_14130c930
{
    uint64_t unk00;   
    uint64_t unk08;   
};

struct Object_14130c930;
void* FUN_141b10d00(BSTArrayBase*);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b114b0(void* allocator);
bool FUN_1413097b0(const void* source, Object_14130c930* destination);
bool FUN_141309620(const void* source, Object_14130c930* destination);
bool FUN_140551440(Object_14130c930* array, uint32_t count);
void FUN_1426f0fb0(Variable_14130c930* destination, const Variable_14130c930& source);
void FUN_1426f0960(Variable*);

struct Object_14130c930
{
    void* allocator;
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Construct()
    {
        allocator = 0;
        heap.data = 0;
        heap.capacity = 0;
        FUN_141b10d00(&base);
    }

    void Destroy()
    {
        if (heap.data)
        {
            Variable_14130c930* variable = static_cast<Variable_14130c930*>(heap.data);
            uint32_t count = base.size;
            for (uint32_t index = 0; index < count; ++index)
            {
                FUN_1426f0960(reinterpret_cast<Variable*>(variable));
                ++variable;
            }
            FUN_141b114b0(this);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};


// src: PC_PDB_2019 0x14130c760
bool FUN_14130c760(const void* infoSource, const void* argSource, Object_14130c930* arArgs)
{
    AllocationContextScope_14130c930 scope;
    scope.Enter(0x12);

    Object_14130c930 infoArgs;
    infoArgs.Construct();

    bool succeeded = FUN_1413097b0(infoSource, &infoArgs);
    if (succeeded)
    {
        Object_14130c930 fragmentArgs;
        fragmentArgs.Construct();

        succeeded = FUN_141309620(argSource, &fragmentArgs);
        if (succeeded)
        {
            uint32_t infoCount = (&infoArgs.base.size)[0];
            uint32_t fragmentCount = fragmentArgs.base.size;
            FUN_140551440(arArgs, fragmentCount + infoCount);

            for (uint32_t index = 0; index < infoArgs.base.size; ++index)
                FUN_1426f0fb0(&static_cast<Variable_14130c930*>(arArgs->heap.data)[index], static_cast<Variable_14130c930*>(infoArgs.heap.data)[index]);

            for (uint32_t index = 0; index < fragmentCount; ++index)
                FUN_1426f0fb0(&static_cast<Variable_14130c930*>(arArgs->heap.data)[infoCount + index], (const Variable_14130c930&)static_cast<Variable_14130c930*>(fragmentArgs.heap.data)[index]);
        }
        fragmentArgs.Destroy();
    }
    infoArgs.Destroy();

    scope.Leave();
    return succeeded;
}
}   // namespace f4m_14130c760

// @f4 0x14130c930
namespace f4m_14130c930 {
struct Variable;

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern uint32_t DAT_1467347b4;

struct AllocationContextScope_14130c930
{
    int32_t previous;   

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

struct Variable_14130c930
{
    uint64_t unk00;   
    uint64_t unk08;   
};

struct Object_14130c930;
void* FUN_141b10d00(BSTArrayBase*);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b114b0(void* allocator);
bool FUN_141309390(const void* source, Object_14130c930* destination);
bool FUN_141309210(const void* source, Object_14130c930* destination);
bool FUN_140551440(Object_14130c930* array, uint32_t count);
void FUN_1426f0fb0(Variable_14130c930* destination, const Variable_14130c930& source);
void FUN_1426f0960(Variable*);

struct Object_14130c930
{
    void* allocator;
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Construct()
    {
        allocator = 0;
        heap.data = 0;
        heap.capacity = 0;
        FUN_141b10d00(&base);
    }

    void Destroy()
    {
        if (heap.data)
        {
            Variable_14130c930* variable = static_cast<Variable_14130c930*>(heap.data);
            uint32_t count = base.size;
            for (uint32_t index = 0; index < count; ++index)
            {
                FUN_1426f0960(reinterpret_cast<Variable*>(variable));
                ++variable;
            }
            FUN_141b114b0(this);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};


// src: PC_PDB_2019 0x14130c930
bool FUN_14130c930(const void* infoSource, const void* argSource, Object_14130c930* arArgs)
{
    AllocationContextScope_14130c930 scope;
    scope.Enter(0x12);

    Object_14130c930 infoArgs;
    infoArgs.Construct();

    bool succeeded = FUN_141309390(infoSource, &infoArgs);
    if (succeeded)
    {
        Object_14130c930 fragmentArgs;
        fragmentArgs.Construct();

        succeeded = FUN_141309210(argSource, &fragmentArgs);
        if (succeeded)
        {
            uint32_t infoCount = (&infoArgs.base.size)[0];
            uint32_t fragmentCount = fragmentArgs.base.size;
            FUN_140551440(arArgs, fragmentCount + infoCount);

            for (uint32_t index = 0; index < infoArgs.base.size; ++index)
                FUN_1426f0fb0(&static_cast<Variable_14130c930*>(arArgs->heap.data)[index], static_cast<Variable_14130c930*>(infoArgs.heap.data)[index]);

            for (uint32_t index = 0; index < fragmentCount; ++index)
                FUN_1426f0fb0(&static_cast<Variable_14130c930*>(arArgs->heap.data)[infoCount + index], (const Variable_14130c930&)static_cast<Variable_14130c930*>(fragmentArgs.heap.data)[index]);
        }
        fragmentArgs.Destroy();
    }
    infoArgs.Destroy();

    scope.Leave();
    return succeeded;
}
}   // namespace f4m_14130c930
